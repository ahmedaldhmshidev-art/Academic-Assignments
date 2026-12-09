

num = int(input("Enter number to check:"))
if num % 3 == 0 and num % 5 == 0 :
    print("fizzbazz")
elif num % 5 == 0:
    print("fizz")
elif num % 3 == 0 :
    print("bazz")
else:
    print(num)
