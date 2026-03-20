/* Mini libc - 提供裸机环境缺失的 libc 函数 */

#include <stddef.h>

/* strnlen - 计算字符串长度，最多检查 n 个字符 */
size_t strnlen(const char *s, size_t n)
{
    size_t len = 0;
    while (len < n && s[len] != '\0')
        len++;
    return len;
}

/* strlen - 计算字符串长度 */
size_t strlen(const char *s)
{
    size_t len = 0;
    while (s[len] != '\0')
        len++;
    return len;
}

/* memmove - 移动内存区域（处理重叠） */
void *memmove(void *dest, const void *src, size_t n)
{
    unsigned char *d = dest;
    const unsigned char *s = src;

    if (d < s) {
        /* 从前往后拷贝 */
        while (n--)
            *d++ = *s++;
    } else if (d > s) {
        /* 从后往前拷贝（处理重叠） */
        d += n;
        s += n;
        while (n--)
            *--d = *--s;
    }
    return dest;
}

/* memcpy - 拷贝内存区域 */
void *memcpy(void *dest, const void *src, size_t n)
{
    unsigned char *d = dest;
    const unsigned char *s = src;
    while (n--)
        *d++ = *s++;
    return dest;
}

/* memset - 填充内存区域 */
void *memset(void *s, int c, size_t n)
{
    unsigned char *p = s;
    while (n--)
        *p++ = (unsigned char)c;
    return s;
}
