import { readFileSync } from 'node:fs'

// Each block is one invocation. Never join tracks across saves or invocations.
const log = readFileSync(process.argv[2], 'utf8').replace(/<[^>]*>/g, ' ')
const row = /MC_V\s+(\d+)\s+(-?\d+)\s+(\d+)\s+(-?\d+)\s+([\d.]+)\s+(-?[\d.]+)\s+(-?[\d.]+)/g
for (const [run, block] of log.split('MC_BEGIN').entries()) {
    if (!run) continue
    const [data, end] = block.split('MC_END')
    const frames = data.split('MC_T').slice(1)
    const slots = new Map()
    for (const [i, frame] of frames.entries()) {
        const time = parseFloat(frame)
        for (const match of frame.matchAll(row)) {
            const [slot, owner, workers, building, fuel, x, z] = match.slice(1).map(Number)
            if (!slots.has(slot)) slots.set(slot, [])
            slots.get(slot).push({i, time, owner, workers, building, fuel, x, z})
        }
    }
    const dates = [...data.matchAll(/MC_DATE\s+(\d+)\s+(\d+)/g)].map(m => +m[2]*365 + +m[1])
    console.log('Run', run, end == null ? 'incomplete' : 'ended', 'frames', frames.length,
        'days', dates.length ? dates.at(-1)-dates[0] : 'unknown')
    for (const [slot, points] of slots) {
        const fuel = points.map(p => p.fuel)
        const owners = new Set(points.filter(p => p.owner >= 0).map(p => p.owner))
        const buildings = [...new Set(points.map(p => p.building))]
        let moving = 0, span = 0, departures = 0
        for (let i=1; i<points.length; i++) {
            const p = points[i-1], q = points[i]
            if (p.fuel !== q.fuel) {
                console.log('fuel change', slot, 'frames', p.i+1, q.i+1, 'mL', p.fuel, q.fuel,
                    'from', p.x, p.z, 'to', q.x, q.z)
            }
            if (q.i !== p.i+1 || q.owner < 0 || p.owner !== q.owner) continue
            if (p.building >= 0 && q.building === -1 && q.workers > 0) departures++
            const distance = Math.hypot(q.x-p.x, q.z-p.z)
            if (distance > 1 && p.workers && q.workers) {
                moving++
                span += distance
                const dt = q.time - p.time
                if (process.argv.includes('--intervals') && dt > 0) {
                    console.log('interval', run, slot, p.time, q.time, distance.toFixed(2),
                        'm', (distance / dt).toFixed(2), 'm/game-s')
                }
            }
        }
        console.log('slot', slot, 'rows', points.length, 'distinct owner IDs', owners.size,
            'departures', departures, 'occupied moving intervals', moving, 'chord sum', Math.round(span),
            'mL', Math.min(...fuel), Math.max(...fuel), 'buildings', buildings.join(','))
    }
}
