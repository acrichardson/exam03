#ifndef BUFFER_SIZE
#define BUFFER_SIZE 32
#endif

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

char *ft_strchr(char *s, char c)
{
    // me
    if (!s || !c)
        return (NULL);

    int i = 0;                     //    needs a NULL check!

    // me
    if (!s)
        return (NULL);

    while (s[i] && s[i] != c)
        i++;
    if (s[i] == c)
        return (s + i);
    return NULL;
}


size_t ft_strlen(char *s)
{
    // me
    if (!s)
        return (0);

    size_t ret = 0;                 //      needs a NULL check!

    // me
    if (!s)
        return (0);

    while (s[ret])
        ret++;
    return ret;
}

// og
// void *ft_memcpy(void *dest, const void *src, size_t n)
// {                                                           //       needs a   NULL check!
//     // me
//     if (!dest || !src)
//         return (NULL);
//     int i = 0;

//     char *destme = (char *)dest;
//     char    *temp = (char *)src;
//     while (i < n)
//     {
//         destme[i] = temp[i];
//         i++;
//     }
//     // while (n-- > 0)                                          // rewrite a whole function
//     //     ((char *)dest)[n] = ((char *)src)[n];
//     return destme;
// }
// llm
void *ft_memcpy(void *dest, const void *src, size_t n)
{
    if (!dest || !src)
        return (NULL);
    
    char *destme = (char *)dest;
    char *temp = (char *)src;
    size_t i = 0;
    
    while (i < n)  // ← CORRECT: Loop until we've copied n bytes
    {
        destme[i] = temp[i];
        i++;
    }
    return destme;
}



int str_append_mem(char **s1, char *s2, size_t size2)
{
    // me
    if (!s1 || ! s2)
        return (0); // make 1 to signal error?

    size_t size1 = ft_strlen(*s1);                       //    add a NULL check!

    char *tmp = malloc(size1 + size2 + 1);                // Modified function 

    if (!tmp)
        return 0;
    
    ft_memcpy(tmp, *s1, size1); // same for testing original
    ft_memcpy(tmp + size1, s2, size2);
    // memcpy(tmp, *s1, size1);
    // memcpy(tmp + size1, s2, size2);
    tmp[size1 + size2] = 0;
    free(*s1);
    *s1 = tmp;
    return 1;
}

int str_append_str(char **s1, char *s2)
{
    return str_append_mem(s1, s2, ft_strlen(s2));
}

char *get_next_line(int fd)
{
    static char b[BUFFER_SIZE + 1] = "";
    char *ret = NULL;
    // replace by official for testing
    char *tmp = ft_strchr(b, '\n');
    // char *tmp = strchr(b, '\n'); // made no diff

    printf("tmp = %d\n", !tmp);
    while (!tmp)
    {
        if (!str_append_str(&ret, b))
        {
            free(ret);
            return NULL;
        }

        int read_ret = read(fd, b, BUFFER_SIZE);
        printf("read_ret = %i\n", read_ret);
        if (read_ret == -1)                                    // add a EOF processing
        {
            free(ret);
            return NULL;
        }

        // important
        // if (read_ret == 0)  // EOF reached
        // {
        //     if (ft_strlen(ret) > 0)  // Return what we have if there's data
        //         return ret;
        //     free(ret);
        //     return NULL;  // No more data
        // }



        if (read_ret == 0)  // EOF reached
        {
            if (ret && ft_strlen(ret) > 0)  // Check ret exists and has data
            {
                b[0] = '\0';  // ← CRITICAL: Clear the buffer for next call
                return ret;
            }
            free(ret);
            return NULL;
        }



        b[read_ret] = 0;
        // tmp = ft_strchr(b, '\n');
        tmp = strchr(b, '\n');
    }
    // printf("tmp2 = %s", tmp);
    if (!str_append_mem(&ret, b, tmp - b + 1))
    {
        // free(ret);
        return NULL;
    }
    size_t remaining_len = ft_strlen(tmp + 1);  // Length of "line2\nline3"

    // Copy "line2\nline3" to the beginning of b
    memcpy(b, tmp + 1, remaining_len + 1);  
    // free temp, free ret free b?                                                    // add a buffer clean after return of a string
    return ret;
}



int main(int ac, char **av)
{
    int fd;
    char *line;
    // // --- Test 1: NULL checks ---
    // printf("ft_strlen(NULL) = %zu (expected 0)\n", ft_strlen(NULL));
    // printf("ft_strchr(NULL,'a') = %p (expected NULL)\n", ft_strchr(NULL, 'a'));
    // printf("ft_memcpy(NULL,NULL,5) = %p (expected NULL)\n\n", ft_memcpy(NULL, NULL, 5));
    // printf("strlen(NULL) = %zu (expected 0)\n", strlen(NULL));
    // printf("strchr(NULL,'a') = %p (expected NULL)\n", strchr(NULL, 'a'));
    // printf("memcpy(NULL,NULL,5) = %p (expected NULL)\n\n", memcpy(NULL, NULL, 5));

    // --- Test 2: empty file ---
    // fd = open("empty.txt", O_RDONLY);
    // printf("Empty file -> %s\n\n", get_next_line(fd)); // должно быть NULL
    // close(fd);

    // // --- Test 3: file without newline ---
    // fd = open("no_newline.txt", O_RDONLY);
    // line = get_next_line(fd);
    // printf("No newline -> %s\n\n", line); // должен вернуть всю строку
    // free(line);
    // close(fd);

    // --- Test 4: normal file with multiple lines ---
    if (ac > 1)
    {
        fd = open(av[1], O_RDONLY);
        // fd = open("normal.txt", O_RDONLY);
        int i = 1;

        int j = 0;
        while ((line = get_next_line(fd)))
        // while (j++ < 4)
        {
            // line = get_next_line(fd);
            printf("Line %d: %s\n", i++, line); // проверим построчное чтение
            free(line);
        }
        close(fd);
    }
    return 0;
}

