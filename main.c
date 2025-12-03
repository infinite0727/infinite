#include <stdio.h>
#include <math.h>


int is_prime(int n){
    if (n<2)
        return 0;
    for (int i=2;i<=sqrt(n);i++){
        if(n%i==0)
            return 0;
    }
    return 1;
}

// 递归生成右截断素数并计数
int count_truncatable(int current, int n) {
    int count = 0;
    int digits[] = {1, 3, 7, 9};  // 只能在右边添加这些数字（避免被2或5整除）

    for (int i = 0; i < 4; i++) {
        int next = current * 10 + digits[i];
        if (next > n) continue;
        if (is_prime(next)==1) {
            count++;  // next本身是右截断素数
            count += count_truncatable(next, n);  // 继续扩展
        }
    }
    return count;
}

int main() {
    int n;
    scanf("%d", &n);

    int total = 0;
    // 一位数的右截断素数
    int single_digit_primes[] = {2, 3, 5, 7};
    for (int i = 0; i < 4; i++) {
        if (single_digit_primes[i] <= n) {
            total++;  // 一位素数本身
            total += count_truncatable(single_digit_primes[i], n);
        }
    }

    printf("%d\n", total);
    return 0;
}
