
import pandas as pd
import matplotlib.pyplot as plt

# قراءة ملف الإكسل

df_read = pd.read_excel('car_data.xlsx')
print("جميع البيانات:")
print(df_read)

# طباعة أول صفين

print("\nأول صفين فقط:")
print(df_read.head(2))

# رسم scatter بين year و count_cars

plt.figure(figsize=(6,4))
plt.scatter(df_read['year'], df_read['count_cars'], color='blue')
plt.xlabel('Year')
plt.ylabel('Count of Cars')
plt.title('Scatter Plot: Year vs Count of Cars')
plt.grid(True)
plt.show()

# رسم histogram لكل الأعمدة

df_read.hist(figsize=(10,6))
plt.suptitle('Histogram for All Columns')
plt.show()
