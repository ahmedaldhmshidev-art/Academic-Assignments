# تعريف دالة تقارن بين رقمين
def min(x, y):
    if x < y:
        print("x أقل من y")
    elif x > y:
        print("x أكبر من y")
    else:
        print("x يساوي y")
a, b = map(int, input("أدخل رقمين مفصولين بمسافة: ").split())
min(a, b)
