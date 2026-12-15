import { readFileSync } from 'node:fs'

const log = readFileSync(process.argv[2], 'utf8').replace(/<[^>]*>/g, ' ')
for (const [run, block] of log.split('PA_BEGIN').entries()) {
    if (!run) continue
    const [data, end] = block.split('PA_END')
    console.log('Run', run, end == null ? 'incomplete' : 'ended')
    const sites = new Map()
    const rows = [...data.matchAll(/PA_(SITE|PARK|WALK|EDGE)\s+(-?\d+)\s+(-?\d+)\s+(-?\d+(?:\.\d+)?)(?:\s+([\d.]+))?/g)]
    for (const [, type, id, kind, count] of rows) {
        if (type === 'SITE') sites.set(id, { kind, count: Number(count), read: 0 })
    }
    for (const [, type, id, target, value, length] of rows) {
        if (type === 'EDGE') {
            if (length != null) console.log('EDGE', id, target, value, length)
        } else if (type === 'SITE') {
            console.log('SITE', id, target, value)
        } else {
            if (type === 'PARK' && sites.has(id)) sites.get(id).read++
            console.log(type, id, target, value, 'targetType', sites.get(target)?.kind ?? '?')
        }
    }
    for (const [id, site] of sites) {
        if (site.read !== site.count) console.log('Partial parking list', id, site.read, 'of', site.count)
    }
}
