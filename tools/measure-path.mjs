import { readFileSync } from 'node:fs'

const names = ['', 'P', 'PA', 'AP', 'PF', 'FP', 'PC', 'CP', 'A']
const log = readFileSync(process.argv[2], 'utf8').replace(/<[^>]*>/g, ' ')
const row = /PT_V\s+([1-8])\s+(\d+)\s+(-?\d+)\s+(-?\d+)\s+(-?\d+)\s+(-?\d+)\s+(\d+)\s+(-?\d+)\s+(-?\d+)\s+(-?\d+(?:\.\d+)?)\s+(-?\d+(?:\.\d+)?)/g
for (const [run, block] of log.split('PT_BEGIN').entries()) {
    if (!run) continue
    const [data, end] = block.split('PT_END')
    const frames = data.split('PT_SAMPLE').slice(1)
    console.log('Run', run, end == null ? 'incomplete' : 'ended', 'frames', frames.length)
    console.log('frame kind slot skills owner occupants building target x z')
    const previous = new Map()
    for (const frame of frames) {
        const sample = parseInt(frame, 10)
        for (const match of frame.matchAll(row)) {
            const [kind, slot, a, b, c, owner, occupants, building, target, x, z] = match.slice(1).map(Number)
            const state = [names[kind], slot, [a,b,c].join('/'), owner, occupants, building, target].join(' ')
            if (previous.get(slot) !== state || process.argv.includes('--all')) {
                console.log(sample, state, x, z)
            }
            previous.set(slot, state)
        }
    }
}
