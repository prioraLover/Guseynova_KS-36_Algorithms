import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

# читаем файл с результатами
df = pd.read_csv(r"C:\!Rukaya\Homework\Algorithms\7\cmake-build-debug\results.csv")

# считаем среднее по 50 повторениям для каждого N
avg = df.groupby("n").mean(numeric_only=True).reset_index()

# График 1 — среднее время вставкМ
plt.figure(figsize=(10, 6))
plt.plot(avg["n"], avg["treap_insert_us"], marker="o", label="Treap")
plt.plot(avg["n"], avg["avl_insert_us"],   marker="o", label="AVL")
plt.xscale("log", base=2)          # ось X в логарифмическом масштабе по основанию 2
plt.xlabel("N (количество элементов)")
plt.ylabel("Среднее время одной вставки (мкс)")
plt.title("Время вставки: Treap vs AVL")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig("graph_insert.png")    # сохраняем в файл
plt.show()

# График 2 — среднее время удаления
plt.figure(figsize=(10, 6))
plt.plot(avg["n"], avg["treap_delete_us"], marker="o", label="Treap")
plt.plot(avg["n"], avg["avl_delete_us"],   marker="o", label="AVL")
plt.xscale("log", base=2)
plt.xlabel("N (количество элементов)")
plt.ylabel("Среднее время одного удаления (мкс)")
plt.title("Время удаления: Treap vs AVL")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig("graph_delete.png")
plt.show()

# График 3 — среднее время поиска
plt.figure(figsize=(10, 6))
plt.plot(avg["n"], avg["treap_search_us"], marker="o", label="Treap")
plt.plot(avg["n"], avg["avl_search_us"],   marker="o", label="AVL")
plt.xscale("log", base=2)
plt.xlabel("N (количество элементов)")
plt.ylabel("Среднее время одного поиска (мкс)")
plt.title("Время поиска: Treap vs AVL")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig("graph_search.png")
plt.show()

# График 4 — максимальная высота дерева от N
plt.figure(figsize=(10, 6))
plt.plot(avg["n"], avg["treap_maxdepth"], marker="o", label="Treap")
plt.plot(avg["n"], avg["avl_maxdepth"],   marker="o", label="AVL")
plt.xscale("log", base=2)
plt.xlabel("N (количество элементов)")
plt.ylabel("Максимальная высота дерева")
plt.title("Максимальная высота: Treap vs AVL")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig("graph_maxdepth.png")
plt.show()

# График 5 — гистограмма максимальной высоты для N=2^18
# берём все 50 повторений последней серии

last_n = df["n"].max()             # находим максимальное N (2^18)
last   = df[df["n"] == last_n]     # берём только строки с этим N

plt.figure(figsize=(10, 6))
plt.hist(last["treap_maxdepth"], bins=20, alpha=0.6, label="Treap")  # alpha = прозрачность
plt.hist(last["avl_maxdepth"],   bins=20, alpha=0.6, label="AVL")
plt.xlabel("Максимальная высота дерева")
plt.ylabel("Количество повторений")
plt.title(f"Распределение максимальной высоты при N={last_n}")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig("graph_hist_maxdepth.png")
plt.show()

# График 6 — гистограмма высот всех веток для N=2^18
# парсим строки с глубинами листьев из последней серии

treap_all_depths = []   # сюда соберём все глубины листьев Treap
avl_all_depths   = []   # сюда соберём все глубины листьев AVL

for _, row in last.iterrows():                      # идём по каждому из 50 повторений
    raw_treap = str(row["treap_leafdepths"]).strip() # берём строку с глубинами Treap
    raw_avl   = str(row["avl_leafdepths"]).strip()   # берём строку с глубинами AVL

    if raw_treap:                                    # если строка не пустая
        treap_all_depths += [int(x) for x in raw_treap.split() if x.isdigit()] # разбиваем по пробелам и добавляем

    if raw_avl:
        avl_all_depths += [int(x) for x in raw_avl.split() if x.isdigit()]

plt.figure(figsize=(10, 6))
plt.hist(treap_all_depths, bins=40, alpha=0.6, label="Treap")
plt.hist(avl_all_depths,   bins=40, alpha=0.6, label="AVL")
plt.xlabel("Глубина ветки (до листа)")
plt.ylabel("Количество веток")
plt.title(f"Распределение глубин веток при N={last_n}")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig("graph_hist_leafdepths.png")
plt.show()

print("Все графики сохранены!")