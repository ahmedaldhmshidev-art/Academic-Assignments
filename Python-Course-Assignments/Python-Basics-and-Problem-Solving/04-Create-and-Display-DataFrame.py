#fist project AI to identify sentiment positive or negative 
def analyze_sentiments(text):
    word_positive = ["happy", "good"]
    word_negative = ["sad", "bad"]
    text = text.lower()
    words = text.split()
    score = 0

    for check in words:
        if check in word_positive:
            score += 1 
        elif check in word_negative:
            score -= 1

    if score > 0 :
       return "The sentiment positive.. "
    elif score < 0 :
       return "The sentiment negative.. "
    else:
       return "The sentiment no positive or negative."
            
ex = input("Enter any sentiment becuse cheke:")
print(analyze_sentiments(ex))