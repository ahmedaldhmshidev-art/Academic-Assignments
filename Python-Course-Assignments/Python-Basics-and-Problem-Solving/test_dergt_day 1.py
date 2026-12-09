name = input("Enter your name:")
print("holle" , name)

#coding counter the sentences
word = input("Enter sentences to count:")
splitting = word.split()
count = len(splitting)
print("Range the sentences:",count)

#يطبع جمله بدون تكرار 
sentences = input("Enter sentences iterative:")
splitting = sentences.split()
set = set(splitting)
for word in set :
 print(word)
 
#check number add or even 
 number = int(input("Enter any number:"))
 if number % 2 == 0 :
  print("even.")
 else:
  print ("add")

#طباعه جدول الضرب 
num = int(input("Enter number to het:"))
for i in range (1 , 11):
 result = num*i 
print ("f {num} * {i} = {result}" , result)


