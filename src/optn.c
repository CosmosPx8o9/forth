#include "optn.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

/* Это часть генерируется optnhash.py для perfect hash.
 */

#define TABLE_SIZE 3
#define HASH_SEED 9

static const char *FLAG_TABLE[TABLE_SIZE] = {
    "-load-dict", // 0
    "-no-repl", // 1
    "-file", // 2
};

/* Конец генерируемой части.
 */

#define LOADDICT_OPTN_ID 0
#define NOREPL_OPTN_ID 1
#define FILE_OPTN_ID 2

int find_flag_id(const char *arg)
{
    uint32_t h = HASH_SEED;
    for (const char *p = arg; *p != '\0'; ++p)
    {
        h = h * 31 + *p;
    }

    uint32_t idx = h % TABLE_SIZE;
    if (FLAG_TABLE[idx] != NULL && strcmp(arg, FLAG_TABLE[idx]) == 0)
    {
        return (int)idx;
    }
    return -1;
}

int parse_cli(int argc, char *argv[], options *opt)
{
    int i;
    for (i = 1; i < argc; ++i)
    {
        switch (find_flag_id(argv[i]))
        {
            case LOADDICT_OPTN_ID:
            {
                if (++i < argc)
                {
                    opt->load_dict = argv[i];
                }
                else
                {
                    goto err_optn;
                }
                break;
            }

            case NOREPL_OPTN_ID:
            {
                opt->no_repl = true;
                break;
            }

            case FILE_OPTN_ID:
            {
                if (++i < argc)
                {
                    opt->fname = argv[i];
                }
                else
                {
                    goto err_optn;
                }
                break;
            }

            default:
            {
                printf("Option not found '%s'\n", argv[i]);
                return 2;
            }
        }
    }
    return 0;

err_optn:
    printf("Options Error '%s'\n", argv[--i]);
    return 1;
}
