fun main() {
println("Algorithm Analysis Project")
println()
println("Dynamic Programming - Knapsack")
println()
val weights = intArrayOf(1, 2, 3)
val values = intArrayOf(10, 15, 40)
print("Enter knapsack capacity: ")
val capacity = readln().toInt()
val result = knapsack(weights,
values,
capacity
)
println()
println("Maximum value = $result")
println()
println("Section Completed")
}
fun knapsack(
weights: IntArray,
values: IntArray,
capacity: Int
): Int {
val n = weights.size
val dp = Array(n + 1) {
IntArray(capacity + 1)
}
for (i in 1..n) {
for (w in 0..capacity) {
if (weights[i - 1] > w) {
dp[i][w] = dp[i - 1][w]
} else {
val take =
values[i - 1] +
dp[i - 1][w - weights[i - 1]]
val leave =
dp[i - 1][w]
dp[i][w] =
maxOf(take, leave)
}
}
}
return dp[n][capacity]
}