import pandas as pd

data = {
    'Name': ['Ali', 'Sara', 'Omar', 'Lina', 'Hassan'],
    'Age': [22, 25, 23, 21, 24],
    'Score': [89, 95, 76, 85, 90]
}

df = pd.DataFrame(data)

print(df.head(3))
