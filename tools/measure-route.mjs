import { readFileSync } from 'node:fs'

// parkpair only. Use interior points of the two branches, away from junctions.
const log = readFileSync(process.argv[2], 'utf8').replace(/<[^>]*>/g, ' ')
const models = ['other','Fiat','22','30','PathTest','MinC']
for (const [run, block] of log.split('RT_BEGIN').entries()) {
    if (!run) continue
    const [data, end] = block.split('RT_END')
    const tracks = new Map()
    const frames = data.split('RT_T').slice(1)
    console.log('Run', run, end == null ? 'incomplete' : 'ended', 'frames', frames.length)
    for (const meta of data.matchAll(/RT_(ROAD|DISTANCE|STATUS)((?:\s+-?[\d.]+)+)/g))
        console.log(meta[1], meta[2].trim().replace(/\s+/g, ' '))
    for (const frame of frames) {
        const time = parseFloat(frame)
        for (const row of frame.matchAll(/RT_V\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(-?\d+)\s+(-?[\d.]+)\s+(-?[\d.]+)/g)) {
            const [slot, model, owner, people, building, x, z] = row.slice(1).map(Number)
            const key = slot + ' ' + models[model] + ' owner=' + owner
            let tag
            if (building >= 0) tag = 'P' + building
            else if (!people) continue
            else if (x > -3528 && x < -3500 && z > 2465 && z < 2536) tag = 'short'
            // Detect approaches that turn back before crossing the sign on 315.
            // The old bypass window alone can miss the turn at the junction.
            else if (x > -3445 && x < -3424 && z > 2465 && z < 2501) tag = 'outer'
            else if (x > -3455 && x < -3424 && z >= 2501 && z < 2522) tag = 'junction'
            else if (x > -3484 && x < -3443 && z > 2508 && z < 2541) tag = 'bypass'
            else if (x < -3540 && x > -3620 && z > 2450 && z < 2505) tag = 'common'
            if (!tag) continue
            if (!tracks.has(key)) tracks.set(key, [])
            const path = tracks.get(key)
            if (path.at(-1)?.tag === tag) path.at(-1).samples++
            else path.push({tag,time,samples:1})
        }
    }
    for (const [key, path] of tracks)
        if (path.some(p => p.tag === 'P25'))
            console.log(key, path.map(p => p.tag + '@' + p.time + '(' + p.samples + ')').join(' '))
}
