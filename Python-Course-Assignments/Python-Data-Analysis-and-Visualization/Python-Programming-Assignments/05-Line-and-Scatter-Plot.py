import matplotlib.pyplot as plt
x = [1, 2, 3, 4, 5]
y = [10, 15, 7, 12, 9]

plt.plot(x, y, label='Line', color='blue')
plt.scatter(x, y, color='red', label='Points')
plt.xlabel('X values')
plt.ylabel('Y values')
plt.title('Line and Scatter Plot Example')
plt.legend()
plt.show()
