fun main() {
println("Algorithm Analysis Project")
println()
println("Recursion - Factorial")
println()
print("Enter a positive number: ")
val number = readln().toInt()
if (number < 0) {
println("Factorial is not defined for negative numbers")
} else {
val result = factorial(number)
println()
println("Factorial of $number = $result")
}
println()
println("Section Completed")
}
fun factorial(n: Int): Long {
if (n <= 1) {
return 1
}
return n * factorial(n - 1)
}
