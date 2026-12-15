// Pass the last complete, fully covered survey to the offline routing test.
import { readFileSync } from 'node:fs'

const log = readFileSync(process.argv[2], 'utf8').replace(/<[^>]*>/g, ' ')
const run = log.split('RS_BEGIN').slice(1).at(-1)
if (!run?.includes('RS_END')) throw Error('Missing or incomplete survey')
const [count, ...edges] = run.split('RS_END')[0].split('RS_EDGE')
if (!edges.length || edges.length !== Number(count)) throw Error('Missing, unfinished or capped fragments')
const rows = edges.map((edge, index) => {
    const fields = edge.trim().split(/\s+/).map(Number)
    if (fields.length !== 11 || !fields.every(Number.isFinite) || fields[0] !== index ||
        !fields.slice(0, 4).every(Number.isInteger) || fields[4] <= 0)
        throw Error('Invalid fragment at index ' + index)
    return fields.join(' ')
})
console.log(rows.join('\n'))
