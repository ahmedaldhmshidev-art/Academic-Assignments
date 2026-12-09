def check(result):
    if result >= 90:
        print("Excellend")
    elif result >= 80:
        print("very good")
    elif result >= 70:
        print("good")
    else:
        print("failed")
        return result
    x=int(input("enter result:"))
    check(x)
    