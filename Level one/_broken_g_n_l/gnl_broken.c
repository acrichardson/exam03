#ifndef BUFFER_SIZE
#define BUFFER_SIZE 32
#endif

#include <string.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

char *ft_strchr(char *s, char c)
{
    // printf("ft_strchr\n");
    if (!s || !c)   //added
        return (NULL);

    int i = 0;                     //    needs a NULL check!
    while (s[i] && s[i] != c)
        i++;
    if (s[i] == c)
        return (s + i);
    return NULL;
}


size_t ft_strlen(char *s)
{
    if (!s) //added
        return 0;

    size_t ret = 0;      //      needs a NULL check!
    while (s[ret])
        ret++;
    return ret;
}


void *ft_memcpy(void *dest, const void *src, size_t n)
{                                                           //       needs a   NULL check!
    if (!dest || !src)
    {
        // printf("error in ft_memcpy\n");
        // printf("dest = %s\nsrc = %s\n\n", (char *)dest, (char *)src);
        return NULL;
    }
    // printf("ft_memcopy\n");
    int i = 0;
    char    *destination = (char *)dest;
    char    *source = (char *)src;
    while(i < n)
    {
        destination[i] = source[i];
        i++;
    }
    // destination[i] = '\0';
    // while (n-- > 0)                                        // rewrite a whole function
    //     ((char *)dest)[n] = ((char *)src)[n];
    return destination;
}

int str_append_mem(char **s1, char *s2, size_t size2)
{
    if (!s1 || !s2)
    {
        // printf("str_append error\n");
        return (0);
    }
    // printf("str_append\n");
    size_t size1 = ft_strlen(*s1);   

    // // THIS WAS PROBLEM, size1 null = a ok
    // if (!size1)
    // {
    //     // printf("size1 error in str_app_mem\n");
    //     // printf("size1 = %zu\n", size1);
    //     return (0);
    // }                    //    add a NULL check!

    char *tmp = malloc(size1 + size2 + 1);                // Modified function 
    if (!tmp)
        return 0;
    ft_memcpy(tmp, *s1, size1);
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
    if(!s1 || !s2)
    {
        // printf("error in str_append\n");
        return (0);
    }
    // printf("str_app_str\n");
    // printf("s1 str_app_str = %s\n", s1[0]);
    return str_append_mem(s1, s2, ft_strlen(s2));
}

char *get_next_line(int fd)
{
    static char b[BUFFER_SIZE + 1] = "";
    char *ret = NULL;
    // char *tmp = ft_strchr(b, '\n');
    // printf("gnl before char *tmp\n");
    // printf("b = %s\n", b);

    char *tmp = ft_strchr(b, '\n');

    // printf("before while gnl\n");
    while (!tmp)
    {
        if (!str_append_str(&ret, b))
        {
            free(ret);   
            return NULL;
        }

        int read_ret = read(fd, b, BUFFER_SIZE);
        // printf("read_ret = %d\n", read_ret);
        if (read_ret == -1)                                    // add a EOF processing
        {
            free(ret);
            return NULL;
        }

        if(read_ret == 0)
        {
            if (ft_strlen(ret) > 0)
            {
                b[0] = '\0';
                return ret;
            }
            free(ret);
            return NULL;
        }

        b[read_ret] = 0;
        tmp = ft_strchr(b, '\n');
    }

    if (!str_append_mem(&ret, b, tmp - b + 1))
    {
        free(ret);
        return NULL;
    }
    
    size_t remaining_len = ft_strlen(tmp + 1);
    if (remaining_len > 0)
        ft_memcpy(b, tmp + 1, remaining_len);                       // add a buffer clean after return of a string
    b[remaining_len] = '\0';

    return ret;
}


int main(int ac, char **av)
{
    // --- Test 1: NULL checks ---
    // printf("ft_strlen(NULL) = %zu (expected 0)\n", ft_strlen(NULL));
    // printf("ft_strchr(NULL,'a') = %p (expected NULL)\n", ft_strchr(NULL, 'a'));
    // printf("ft_memcpy(NULL,NULL,5) = %p (expected NULL)\n\n", ft_memcpy(NULL, NULL, 5));

    // // --- Test 2: empty file ---
    // int fd = open("empty.txt", O_RDONLY);
    // printf("Empty file -> %s\n\n", get_next_line(fd)); // должно быть NULL
    // close(fd);

    // // --- Test 3: file without newline ---
    // fd = open("no_newline.txt", O_RDONLY);
    // char *line = get_next_line(fd);
    // printf("No newline -> %s\n\n", line); // должен вернуть всю строку
    // free(line);
    // close(fd);

    // --- Test 4: normal file with multiple lines ---
    printf("main\n");
    int fd;
    char *line;

    // printf("before if\n");
    if (ac > 1)
    {
        // printf("before open\n");
        fd = open(av[1], O_RDONLY);
        printf("after open\n");

        if (!fd)
        {
            printf("no fd");
            return (1);
        }
        printf("after if !fd\n");
        int i = 1;

        int j = 0;
        // while (j < 4)
        while ((line = get_next_line(fd)))
        {
            // line = get_next_line(fd);
            printf("Line %d: %s", i++, line); // проверим построчное чтение
            free(line);
            j++;
        }
        // printf("main after while\n");
        close(fd);
    }
    return 0;
}