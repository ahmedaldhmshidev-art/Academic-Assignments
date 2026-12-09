import numpy as np
import matplotlib.pyplot as plt

# إنشاء مجال الأرقام من 0 إلى 100
x = np.linspace(0, 100, 1000)
y = np.sin(x)
plt.plot(x, y, label='Sine Wave', color='blue')
plt.xlabel('X')
plt.ylabel('sin(X)')
plt.title('Sine Function from 0 to 100')
plt.grid(True)
plt.legend()
plt.show()
