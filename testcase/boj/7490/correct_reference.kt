private val br = System.`in`.bufferedReader()
private val bw = System.out.bufferedWriter()

fun main() {
    solve()
    bw.close()
}

private fun solve() {
    val t = readInt()
    repeat(t) {
        val n = readInt()
        solveProblem(n)
        if(it != t-1) {
            println()
        }
    }
}

private fun solveProblem(n: Int) {
    dfs(2, 1, 1, 0, n,  "1")
}

private fun dfs(nxtDigit: Int, nxtNum: Int, nxtFactor: Int, acc: Int, n: Int, resStr: String) {
    if(nxtDigit == n+1) {
        if(acc + nxtFactor * nxtNum == 0) {
            println(resStr)
        }
        return
    }
    dfs(nxtDigit+1, nxtNum * 10 + nxtDigit, nxtFactor, acc, n, "$resStr $nxtDigit")
    dfs(nxtDigit+1, nxtDigit, 1, acc + nxtNum * nxtFactor, n, "$resStr+$nxtDigit")
    dfs(nxtDigit+1, nxtDigit, -1, acc + nxtNum * nxtFactor, n, "$resStr-$nxtDigit")
}

private fun readInt() = br.readLine().toInt()
