
#كود يتاكد ان المستخدم ادخل رقمين و يقوم بجمعها و ضرب المجموع في 2  
num = input("Enter number conect two number:")
while len(num) != 2 or not num.isdigit():
 num = input("Most enter namber conect two number:")
sum_isdigit = int(num[0])+ int(num[1])
hit_2 = sum_isdigit * 2
print(f"You Enter number is:{num} \n Sum two number: {sum_isdigit} \n Hit sum in two: {hit_2}")
