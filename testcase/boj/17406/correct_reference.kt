private val br = System.`in`.bufferedReader()
private val bw = System.out.bufferedWriter()

fun main() {
    solve()
    bw.close()
}

private fun rotate(arr: Array<IntArray>, r: Int, c: Int, sInit: Int) {
    for (s in 1..sInit) {
        val indexes = ArrayList<Pair<Int, Int>>()
        for (i in -s..s) {
            indexes.add(Pair(r - s, c + i))
        }
        for (i in -s + 1..s) {
            indexes.add(Pair(r + i, c + s))
        }
        for (i in s - 1 downTo -s) {
            indexes.add(Pair(r + s, c + i))
        }
        for (i in s - 1 downTo -s + 1) {
            indexes.add(Pair(r + i, c - s))
        }
//        println("at r = $r, c = $c, s = $s")
//        // print out indexes
//        indexes.forEach { println(it) }
        val size = indexes.size
        val values = ArrayList<Int>()
        for (i in 0 until size) {
            val (x, y) = indexes[i]
            values.add(arr[x][y])
        }
        for (i in 0 until size) {
            val (x, y) = indexes[i]
            arr[x][y] = values[(i + size - 1) % size]
        }
    }

}

private fun calculateScore(arr: Array<IntArray>): Int {
    val sumOfEachRow = Array(arr.size) { arr[it].sum() }
    return sumOfEachRow.min()
}

private var minScore = Int.MAX_VALUE
private var order = ArrayList<Int>()
private fun dfs(arr: Array<IntArray>, commands: Array<IntArray>, visited: BooleanArray, depth: Int, n: Int, m: Int, k: Int) {
    if (depth == k) {
        // rotate
        val arrCopy = Array(n) { arr[it].copyOf() }
        for (i in order) {
            val (r, c, s) = commands[i]
            rotate(arrCopy, r - 1, c - 1, s)
        }
        // calculate sum of each row
        val score = calculateScore(arrCopy)
        minScore = minOf(minScore, score)
    }
    for (i in 0 until k) {
        if (visited[i]) continue
        visited[i] = true
        order.add(i)
        dfs(arr, commands, visited, depth + 1, n, m, k)
        visited[i] = false
        order.removeAt(order.size - 1)
    }
}

private fun solve() {
    val (n, m, k) = readList()
    val arr = Array(n) { readList().toIntArray() }
    val commands = Array(k) { readList().toIntArray() }
    val visited = BooleanArray(k)
    dfs(arr, commands, visited, 0, n, m, k)
    println(minScore)
}

private fun readInt() = br.readLine().toInt()

private fun readList() =
        br.readLine().split(" ").map { it.toInt() }
