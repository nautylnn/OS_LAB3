import matplotlib.pyplot as plt

N_THREADS = [2, 4, 8, 16, 32, 64] 

TIME_APPROACH_2 = [0.26, 0.13, 0.07, 0.04, 0.03, 0.03] 


TIME_APPROACH_3 = [0.27, 0.15, 0.08, 0.05, 0.04, 0.04] 


plt.figure(figsize=(10, 6))


plt.plot(N_THREADS, TIME_APPROACH_2, 
         marker='o', color='green', 
         linestyle='-',
         label='Approach 2 (Local Count)')


plt.plot(N_THREADS, TIME_APPROACH_3, 
         marker='s', color='red', 
         linestyle='--',
         label='Approach 3 (Shared Variable + Mutex Optimized)')


plt.title('So sánh Thời gian thực thi Đa luồng: Local vs Shared', fontsize=16)
plt.xlabel('Số luồng (N)', fontsize=12)
plt.ylabel('Thời gian thực thi (giây)', fontsize=12)

plt.xticks(N_THREADS) 
plt.grid(True, linestyle=':', alpha=0.6) 
plt.legend()
plt.tight_layout() 


plt.savefig('monte_carlo_time_comparison.png') 
plt.show()

print("Biểu đồ so sánh đã được tạo và lưu vào file: monte_carlo_time_comparison.png")
