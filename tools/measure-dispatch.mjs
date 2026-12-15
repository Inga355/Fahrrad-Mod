import { readFileSync } from 'node:fs'

const log = readFileSync(process.argv[2], 'utf8').replace(/<[^>]*>/g, ' ')
const sites = log.split('DS_FIRES').at(-1).split('DS_END')[0]
if (log.includes('DS_FIRES')) {
    console.log('Fires setting', parseInt(sites, 10))
    for (const entry of sites.matchAll(/DS_(SITE|COVER)\s+([-\d.\s]+)/g)) {
        console.log(entry[1], entry[2].trim().replace(/\s+/g, ' '))
    }
}

for (const [run, block] of log.split('DT_BEGIN').entries()) {
    if (!run) continue
    const [data, end] = block.split('DT_END')
    console.log('Run', run, end == null ? 'incomplete' : 'ended')
    console.log('sample slot time building home target x z')
    const last = new Map()
    for (const m of data.matchAll(/DT_V\s+(\d+)\s+(\d+)\s+([\d.]+)\s+(-?\d+)\s+(-?\d+)\s+(-?\d+)\s+(-?[\d.]+)\s+(-?[\d.]+)/g)) {
        const [, sample, slot, time, ...state] = m
        if (last.get(slot) !== state.join(' ') || process.argv.includes('--all')) {
            console.log(sample, slot, time, ...state)
        }
        last.set(slot, state.join(' '))
    }
}
