import { readFileSync } from 'node:fs'

const log = readFileSync(process.argv[2], 'utf8').replace(/<[^>]*>/g, ' ')
const run = log.split('PAIR_BEGIN').slice(1).at(-1)
if (!run) throw Error('Missing PAIR_BEGIN')
const [data, end] = run.split('PAIR_END')
const frames = data.split('PAIR_T').slice(1)
console.log(end == null ? 'Partial' : 'Ended', frames.length)
const trips = new Map()
const moving = new Map()
let active = new Map()
for (const frame of frames) {
    const next = new Map()
    for (const row of frame.split('PAIR_V').slice(1)) {
        const fields = row.trim().split(/\s+/).slice(0, 9).map(Number)
        if (fields.length !== 9 || !fields.every(Number.isFinite)) continue
        const [slot, model, owner, people, site, stops, dest, x, z] = fields
        const key = [slot, model, owner].join('/')
        const last = active.get(key)
        if (site >= 0) {
            if (last?.samples >= 2 && site !== last.from) {
                const path = {model, samples:last.samples, targets:[...last.targets],
                    branches:[...last.branches]}
                const pair = (last.from ?? '?') + '>' + site
                if (last.from === null || last.targets.size !== 1 || !last.targets.has(site)) {
                    console.log('Unconfirmed', pair, JSON.stringify(path))
                } else {
                    if (!trips.has(pair)) trips.set(pair, [])
                    trips.get(pair).push(path)
                }
            }
            next.set(key, {from:site, samples:0, targets:new Set(), branches:new Set()})
        } else if (people > 0) {
            const group = [model, stops, dest].join('/')
            moving.set(group, (moving.get(group) ?? 0) + 1)
            const leg = last ?? {from:null, samples:0, targets:new Set(), branches:new Set()}
            leg.samples++
            leg.targets.add(dest)
            if (x > -3528 && x < -3500 && z > 2465 && z < 2536) leg.branches.add('short')
            if (x > -3484 && x < -3456 && z > 2522 && z < 2541) leg.branches.add('bypass')
            next.set(key, leg)
        }
    }
    active = next
}
console.log('Occupied samples by model/stops/target', Object.fromEntries(moving))
for (const [pair, paths] of trips) {
    const mixed = paths.some(t => t.model === 1) && paths.some(t => t.model === 2 || t.model === 3)
    console.log(pair, mixed ? 'MATCH' : 'single class', JSON.stringify(paths))
}
