#coding counts the letters is dupli

word = input ("Enter any word:")
counts  = {}
for char  in word:
    if char in counts :
        counts [char]+=1 
    else:
     counts [char]=1
     


     for char in counts :

        print(char ,":" , counts[char])
