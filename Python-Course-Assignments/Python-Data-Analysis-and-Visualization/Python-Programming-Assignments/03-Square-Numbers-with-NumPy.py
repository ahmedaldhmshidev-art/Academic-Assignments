import numpy as np

def square_values(numbers):
    return np.square(np.array(numbers))

nums = [1, 2, 3, 4, 5]
squared = square_values(nums)
print(squared)
