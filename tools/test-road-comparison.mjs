import assert from 'node:assert/strict'
import { spawnSync } from 'node:child_process'

// Two entrances, a 10 m shortcut, a 20 m bypass and an unverified one-way edge.
const edges = [
    '0 0 11 -1 5 -5 0 0 0 0 0',
    '1 0 -1 -1 10 0 0 0 10 0 0',
    '2 0 -1 12 5 10 0 0 15 0 0',
    '3 0 -1 -1 20 0 0 0 10 0 0',
    '4 1 -1 -1 8 0 0 0 10 0 0',
]
function run(mark, input = edges, status = 0) {
    const result = spawnSync(process.argv[2], ['11', '12', String(mark)], {
        input: input.join('\n'), encoding: 'utf8',
    })
    assert.equal(result.status, status, result.error?.message ?? result.stderr)
    return result.stdout.trim().split(/\r?\n/)
}

for (const bypass of [true, false]) {
    const lines = run(1, edges.filter((_, i) => bypass || i !== 3))
    assert.equal(lines.length, 12)
    for (let i = 0; i < lines.length; i += 3) {
        assert.match(lines[i], /restricted=-1 metres=20 via 0 1 2$/)
        const bike = lines[i].includes('/test_bicycle_')
        for (const reverse of [0, 1]) {
            const path = [0, bike ? 1 : 3, 2]
            if (reverse) path.reverse()
            const expected = bike || bypass ? 'metres=' + (bike ? 20 : 30) + ' via ' + path.join(' ') : 'unreachable'
            assert.ok(lines[i + 1 + reverse].endsWith('restricted=1 ' + expected))
        }
    }
}
run(4, edges, 2)
// Direction 2 blocks the shortcut outbound even for registered bicycles.
const directed = edges.map(row => row.replace(/^1 0 /, '1 2 '))
const lines = run(1, directed)
for (let i = 0; i < lines.length; i += 3) {
    assert.match(lines[i], /metres=30 via 0 3 2$/)
    assert.match(lines[i+1], /metres=30 via 0 3 2$/)
    assert.match(lines[i+2], lines[i].includes('/test_bicycle_')
        ? /metres=20 via 2 1 0$/ : /metres=30 via 2 3 0$/)
}
assert.match(run(1, directed.slice(0, 3))[0], /unreachable$/)
run('1x', edges, 2)
run(1, [...edges, edges[0]], 2)
console.log('Road comparison tests passed')
