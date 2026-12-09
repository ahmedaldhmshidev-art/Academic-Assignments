#What is the output following code:
import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
import pylab as plt
import math
x_val = np.linspace(5, 10, 5)
y_val = [ math.sqrt(i) for i in x_val]
plt.xlabel('x_val')
plt.ylabel('y_val')
plt.title("sqrt linspac")
plt.plot(x_val, y_val, 'r')
plt.show()