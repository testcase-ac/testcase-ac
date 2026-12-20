const fs = require('fs');
const [first, second, ...input] = fs.readFileSync('/dev/stdin').toString().trim().split('\n');

const [n, m] = first.split(' ').map(Number);
const bosses = [-1, ...second.split(' ').map(Number)];
const graph = Array(n + 1)
    .fill()
    .map(() => []);

for (let i = 2; i < bosses.length; i++) {
    graph[bosses[i]].push(i);
}

const dp = Array(n + 1).fill(0);

for (let i = 0; i < m; i++) {
    const [boss, degree] = input[i].split(' ').map(Number);
    dp[boss] += degree;
}

function dfs(node, point) {
    dp[node] = point;
    for (const next of graph[node]) {
        dfs(next, point + dp[next]);
    }
}

dfs(1, 0);

console.log(dp.slice(1).join(' '));
