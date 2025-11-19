import matplotlib.pyplot as plt

N_THREADS = [2, 4, 8, 16, 32, 64]  
SPEEDUP_VALUES = [1.9, 3.7, 6.8, 12.5, 20.1, 25.5] 

N_THREADS.insert(0, 1)
SPEEDUP_VALUES.insert(0, 1.0)

plt.figure(figsize=(10, 6))

plt.plot(N_THREADS, SPEEDUP_VALUES, 
         marker='D',        
         linestyle='-',       
         color='blue', 
         label='Speedup Thực nghiệm (Approach 2)')

plt.plot(N_THREADS, N_THREADS, 
         linestyle='--',      
         color='red', 
         label='Speedup Lý tưởng (S = N)')

plt.title('Biểu đồ Speedup Monte Carlo (Approach 2: Local Count)', fontsize=16)
plt.xlabel('Số luồng (N)', fontsize=12)
plt.ylabel('Speedup (T₁ / Tₙ)', fontsize=12)

plt.xticks(N_THREADS) 
plt.grid(True, linestyle=':', alpha=0.6) 
plt.legend()
plt.tight_layout() 


plt.savefig('monte_carlo_speedup_approach2.png') 
plt.show()
