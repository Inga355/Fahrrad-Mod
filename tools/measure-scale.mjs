import { readFileSync } from 'node:fs'

const log = readFileSync(process.argv[2], 'utf8').replace(/<[^>]*>/g, ' ')
const row = /SC_V\s+(\d+)\s+(\d+)\s+(-?\d+)\s+(-?[\d.]+)\s+(-?[\d.]+)\s+([\d.]+)\s+(-?[\d.]+)/g
const distance = (a,b) => Math.hypot(a.x-b.x, a.z-b.z)
for (const [run,block] of log.split('SC_BEGIN').entries()) {
    if (!run) continue
    const [data,end] = block.split('SC_END')
    const frames = data.split('SC_T').slice(1)
    const tracks = new Map()
    for (const [i,frame] of frames.entries()) {
        const [wall,sim] = frame.trim().split(/\s+/,2).map(Number)
        for (const match of frame.matchAll(row)) {
            const [kind,slot,site,x,z,capacity,ppm] = match.slice(1).map(Number)
            const ml = kind>=16 && kind<=19 ? capacity/1000 : capacity
            if (!tracks.has(slot)) tracks.set(slot,[])
            tracks.get(slot).push({i,wall,sim,kind,site,x,z,ml,ppm})
        }
    }
    console.log('Run',run,end == null ? 'incomplete' : 'ended',frames.length)
    for (const [slot,track] of tracks) {
        const first=track[0], last=track.at(-1), gates=[], speeds=[]
        let length=0
        for (let i=1;i<track.length;i++) {
            const a=track[i-1], b=track[i], d=distance(a,b)
            if (a.i+1!==b.i || a.kind!==b.kind || b.sim<=a.sim || d>45) continue
            length+=d
            for (const z of [2540,2440]) {
                const f=(z-a.z)/(b.z-a.z)
                if (!(f>=0 && f<1)) continue
                const x=a.x+f*(b.x-a.x)
                if (Math.abs(x-(-3628+(z-2540)*0.175))>10) continue
                gates.push({x,z,wall:a.wall+f*(b.wall-a.wall)})
            }
            if (i<4) continue
            const p=track[i-4]
            if (p.i+4===b.i && p.kind===b.kind && b.wall>p.wall && b.sim>p.sim &&
                p.site===-1 && b.site===-1 && distance(p,b)<100)
                speeds.push(distance(p,b)/(b.wall-p.wall))
        }
        if (length<1 && slot<64) continue
        const fuel=track.map(p=>p.ppm)
        const [a,b]=gates
        const speed=gates.length===2 && a.z!==b.z ? (distance(a,b)/(b.wall-a.wall)).toFixed(2) : '-'
        console.log(first.kind,slot,track.length,first.site,last.site,Math.round(length),
            'gate',speed,'peak2s',Math.max(0,...speeds).toFixed(2),'mL',first.ml,
            'ppm',first.ppm,Math.min(...fuel),Math.max(...fuel),last.ppm)
    }
}
