import sys

def read_matrix(filename):
    with open(filename, 'r', encoding='utf-8') as f:
        lines = [line.strip() for line in f if line.strip()]

    start_v = int(lines[0])
    
    matrix_lines = lines[1:]
    
    n = len(matrix_lines)
    
    adj_matrix = []
    for _ in range(n):
        row = [float('inf')] * n
        adj_matrix.append(row)
    
    for i in range(n):
        parts = matrix_lines[i].split()
        for j in range(i, n):
            if parts[j] != '-':
                weight = int(parts[j])
                adj_matrix[i][j] = weight
                adj_matrix[j][i] = weight
                
    return start_v, n, adj_matrix


def format_cost(val):
    if val == float('inf'):
        return "∞"
    else:
        return str(val)


def print_init(matrix, n):
    print("Исходный граф:")
    for row in matrix:
        print(" ".join(f"{format_cost(x):>4}" for x in row))
    print()
    

def ford_bellman(start, n, matrix):
    
    D_prev = [float('inf')] * n 
    D_prev[start - 1] = 0
    
    history = [D_prev.copy()]
    
    print(f"Начальный массив D⁰ = ({', '.join(format_cost(x) for x in D_prev)})\n")

    step = 0
    while True:
        
        step += 1
        D_curr = D_prev.copy()
        change_flag = False
        
        print(f"Шаг {step}:")
        
        
        for i in range(n): 
            
            cand = [D_prev[i]] 
            
            rowform = [f"D^({step-1})({i+1})"]
            
            for j in range(n):
                
                if i != j and matrix[j][i] != float('inf') and D_prev[j] != float('inf'):
                    cost = D_prev[j] + matrix[j][i]
                    cand.append(cost)
                    rowform.append(f"D^({step-1})({j+1})+C({j+1},{i+1})")
            
            best_cost = min(cand)
            
            if best_cost < D_curr[i]:
                D_curr[i] = best_cost
                change_flag = True
            
            if all(c == float('inf') for c in cand):
                print(f"D^({step})({i+1}) = ∞;")
            else:
                print(f"D^({step})({i+1}) = min({', '.join(rowform)}) = {format_cost(D_curr[i])};")
        
        if not change_flag:
            print("Значения не изменились.\n")
            history.append(D_curr.copy())
            break
        else:
            print(f"Итог: D^({step}) = ({', '.join(format_cost(x) for x in D_curr)})\n")
            history.append(D_curr.copy())
        
        D_prev = D_curr
        
        if step > n + 1:
            print("Достигнуто максимальное число шагов.\n")
            break
    
    return history

def print_final(history, n, start):
    
    print("итоговая таблица шагов стабилизации:")
    header = "Шаг | " + " | ".join(f"V{i}" for i in range(1, n+1))
    print(header)
    print("-" * len(header))
    
    for k, D in enumerate(history):
        row = f"D^{k:<2}| " + " | ".join(f"{format_cost(D[i]):<2}" for i in range(n))
        print(row)
    
    print("\nКратчайшие пути:")
    final_D = history[-1]
    for i in range(n):
        if i == start - 1:
            continue
        if final_D[i] == float('inf'):
            print(f"{start} -> {i+1}: пути не существует")
        else:
            print(f"{start} -> {i+1}: стоимость = {final_D[i]}")




if __name__ == "__main__":
    filename = "file.txt"
    start_v, n, adj_matrix = read_matrix(filename)
    
    print_init(adj_matrix, n)
    
    history = ford_bellman(start_v, n, adj_matrix)
    print_final(history, n, start_v)