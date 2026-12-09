fun main() {
 println("Algorithm Analysis Project")
 println("األول القسم Searching & Sorting ")
 println()
 print("Enter array size: ")
 val size = readln().toInt()
 val arr = IntArray(size)
 for (i in arr.indices) {
 print("Enter element ${i + 1}: ")
 arr[i] = readln().toInt()
 }
 println()
 println("Original Array:")
printArray(arr)
// Linear Search
println()
println("Linear Search")
print("Enter value to search: ")
val linearTarget = readln().toInt()
val linearResult = linearSearch(arr, linearTarget)
if (linearResult != -1) {
println("Value found at index $linearResult")
} else {
println("Value not found")
}
// Merge Sort
println()
println("Merge Sort")
val sortedArray = mergeSort(arr)
println("Sorted Array:")
printArray(sortedArray)
// Binary Search
println()
println("Binary Search")
print("Enter value to search: ")
val binaryTarget = readln().toInt()
val binaryResult = binarySearch(
sortedArray,
binaryTarget
)
if (binaryResult != -1) {
println("Value found at index $binaryResult")
} else {
println("Value not found")
}
println()
println("Section Completed")
}
fun linearSearch(
arr: IntArray,
target: Int
): Int {
for (i in arr.indices) {
if (arr[i] == target) {
return i
}
}
return -1
}
fun mergeSort(
arr: IntArray
): IntArray {
if (arr.size <= 1) {
return arr
}
val mid = arr.size / 2
val left = mergeSort(
arr.sliceArray(
0 until mid
)
)
val right = mergeSort(
arr.sliceArray(
mid until arr.size
)
)
return merge(left, right)
}
fun merge(
left: IntArray,
right: IntArray
): IntArray {
    val result = mutableListOf<Int>()
var i = 0
var j = 0
while (
i < left.size &&
j < right.size
) {
if (left[i] < right[j]) {
result.add(left[i])
i++
} else {
result.add(right[j])
j++
}
}
while (i < left.size) {
result.add(left[i])
i++
}
while (j < right.size) {
result.add(right[j])
j++
}
return result.toIntArray()
}
fun binarySearch(
arr: IntArray,
target: Int
): Int {
var left = 0
var right = arr.size - 1
while (left <= right) {
val mid =
(left + right) / 2
if (arr[mid] == target) {
return mid
}
if (target > arr[mid]) {
left = mid + 1
} else {
right = mid - 1
}
}
return -1
}
fun printArray(
arr: IntArray
) {
for (item in arr) {
print("$item ")
}
println()
}