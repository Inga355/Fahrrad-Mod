import { readFileSync } from 'node:fs'

const log = readFileSync(process.argv[2], 'utf8').replace(/<[^>]*>/g, ' ')
const distance = (a,b) => Math.hypot(a.x-b.x, a.z-b.z)
const groups = new Map()
const number = '-?\\d+(?:\\.\\d+)?'
const record = new RegExp(`SB_(T|V|P)\\s+(${number})\\s+(${number})(?:\\s+(${number}))?(?:\\s+(${number}))?`, 'g')
let run = 0
for (const [block] of log.matchAll(/SB_BEGIN(?:(?!SB_BEGIN)[\s\S])*?SB_END/g)) {
    run++
    const frames = []
    for (const [,type,a,b,c,d] of block.matchAll(record)) {
        if (type === 'T') {
            frames.push({wall:+a, sim:+b, points:new Map()})
            continue
        }
        const person = type === 'P'
        const x = +(person ? b : c), z = +(person ? c : d)
        if (!(Math.abs(x)<12000 && Math.abs(z)<12000 && Math.hypot(x,z)>1)) continue
        frames.at(-1).points.set(type+a, {x,z,kind:person?'walk?':b})
    }
    if (frames.length < 3) continue
    const rate = (frames.at(-1).sim-frames[0].sim)/(frames.at(-1).wall-frames[0].wall)
    if (![1,2].some(r=>Math.abs(rate-r)<0.05)) continue
    console.log('Run',run,'sim/wall',rate.toFixed(3))
    // Optional gates for the local Inkershta depot transfer, in either direction.
    if (process.argv.includes('--depot')) {
        for (const key of ['V56','V57','V58','V59','V60','V61','V62','V63']) {
            const crossings=[]
            for (let i=1;i<frames.length;i++) {
                const a=frames[i-1], b=frames[i]
                const p=a.points.get(key), q=b.points.get(key)
                if (!p || !q || p.kind!==q.kind || distance(p,q)>45) continue
                for (const x of [-3545,-3485]) {
                    const t=(x-p.x)/(q.x-p.x)
                    if (!(t>=0 && t<1)) continue
                    const z=p.z+t*(q.z-p.z)
                    if (Math.abs(z-(2570-(x+3550)*0.535))>8) continue
                    crossings.push({x,z,wall:a.wall+t*(b.wall-a.wall),sim:a.sim+t*(b.sim-a.sim)})
                }
            }
            if (crossings.length!==2 || crossings[0].x===crossings[1].x) continue
            const [a,b]=crossings
            console.log(key,frames[0].points.get(key)?.kind,'from',a.x,'length',distance(a,b).toFixed(1),
                'wall', (b.wall-a.wall).toFixed(2),'sim',(b.sim-a.sim).toFixed(2))
        }
    }
    for (const frame of frames) {
        const vehicles = [...frame.points.values()].filter(p=>p.kind!=='walk?')
        for (const [key,p] of frame.points)
            if (p.kind==='walk?' && vehicles.some(v=>distance(v,p)<3)) frame.points.delete(key)
    }
    let previous = new Map()
    for (let i=1;i<frames.length;i++) {
        const f=frames[i], g=frames[i-1], dt=f.sim-g.sim, dw=f.wall-g.wall
        const moving = new Map()
        for (const [key,p] of f.points) {
            const q=g.points.get(key)
            if (!q || q.kind!==p.kind || p.kind==='0' || dt<=0 || dw<=0) continue
            const speed=distance(p,q)/dt
            if (speed<0.1 || speed>40) continue
            moving.set(key,p.kind)
            if (previous.get(key)!==p.kind) continue
            const label=Math.round(rate)+'x '+p.kind
            if (!groups.has(label)) groups.set(label, {ids:new Set(),sim:[],wall:[]})
            const row=groups.get(label)
            row.ids.add(key)
            row.sim.push(speed)
            row.wall.push(distance(p,q)/dw)
        }
        previous=moving
    }
}
function quantile(values,fraction) {
    values.sort((a,b)=>a-b)
    return values[Math.round((values.length-1)*fraction)].toFixed(2)
}
for (const [label,{ids,sim,wall}] of groups)
    console.log(label, 'slots',ids.size,'n',sim.length,'sim p50/p90',quantile(sim,.5),quantile(sim,.9),'wall p50',quantile(wall,.5))
