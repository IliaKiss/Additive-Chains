import matplotlib.pyplot as plt
import pandas as pd


"""### Столбчатая диаграмма для сравнения m=2 и 2 < m < 10 ###
df = pd.read_csv("mins.csv")

x = [str(i) for i in range(2, 10)]
b = [len(df[df["Base"] == int(base)]) for base in x]

b_dict = dict(zip(x, b))
sorted_b_dict = {k: v for k, v in sorted(b_dict.items(), key=lambda item: item[1])}

keys = list(b_dict.keys())
values = list(b_dict.values())

skeys = list(sorted_b_dict.keys())
svalues = list(sorted_b_dict.values())

plt.figure(figsize=(20, 13))

# Левый график - сортировка столбцов по значению m
plt.subplot(121)
bc1 = plt.bar(keys, values)
plt.bar_label(bc1, values)

# Правый график - сортировка по возрастанию высоты столбцов
plt.subplot(122)
bc2 = plt.bar(skeys, svalues)
plt.bar_label(bc2, svalues)

plt.savefig("compare")"""


### Поиск оптимальных сидов для 5, 6, 7 и 9 ###

"""for base in [5, 6, 7, 9]:
    base_df = pd.read_csv(f"base{base}seeds.csv")

    seeds = list(set(base_df['Min seed'].tolist()))
    occurences = [len(base_df[base_df["Min seed"] == seed]) for seed in seeds]

    output_df = pd.concat([pd.Series(seeds, name='Seed'), pd.Series(occurences, name='Frequency')], axis=1)
    output_df.to_csv(f"base{base}minseeds.csv", index=False)"""

###

output_df = pd.read_csv("base5minseeds.csv")
for base in [6, 7, 9]:
    base_df = pd.read_csv(f"base{base}minseeds.csv")
    output_df = pd.concat([output_df, base_df], axis="index", ignore_index=True)

output_df = output_df.groupby("Seed", as_index=False)["Frequency"].sum()
output_df.to_csv("seeds.csv", index=False)