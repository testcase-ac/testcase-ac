private val br = System.`in`.bufferedReader()
private val bw = System.out.bufferedWriter()

fun main() {
    solve()
    bw.close()
}
/*
각 l번 인덱스에 대해서: 가장 멀리갈 수 있는 r을 찾음. 그러면 l에서 시작하는 건 r-l+1 개 있는거
l을 늘리면 r도 같이 증가할테니.. 거기서부터 r을 같이 늘려감
 */
private fun solve() {
    val n = readInt()
    val ls = readList()

    val seen = BooleanArray(100001) { false }
    var r = 0
    var ans: Long = 0
    for(l in 0 until n) {
        while(r < n && !seen[ls[r]]) {
            seen[ls[r]] = true
            r += 1
        }
        ans += r - l
        seen[ls[l]] = false
    }
    println(ans)
}

private fun readInt() = br.readLine().toInt()

private fun readList() =
    br.readLine().split(" ").map { it.toInt() }
