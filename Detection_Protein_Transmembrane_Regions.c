
#include <stdio.h>
#include <string.h>

int main()
{
    char seq[1000];

    int len, i, j, k, n, best, count, w = 20;
    float sum, avg[1000];

    float h[26] = {0.616, 0, 0.680, 0.028, 0.043,
                   1.000, 0.501, 0.165, 0.943, 0,
                   0.283, 0.943, 0.738, 0.236, 0,
                   0.711, 0.251, 0.000, 0.359, 0.450,
                   0, 0.825, 0.878, 0, 0.880, 0};

    scanf("%s", seq);

    len = strlen(seq);

    printf("%s\n", seq);

    for(i = 0; i < len; i++)
    {
        if(seq[i] == 'D' || seq[i] == 'E' ||
           seq[i] == 'H' || seq[i] == 'K' ||
           seq[i] == 'N' || seq[i] == 'Q' ||
           seq[i] == 'R')
        {
            printf(" ");
        }

        if(seq[i] == 'S' || seq[i] == 'T' ||
           seq[i] == 'G')
        {
            printf(".");
        }

        if(seq[i] == 'A' || seq[i] == 'C' ||
           seq[i] == 'M' || seq[i] == 'P')
        {
            printf(":");
        }

        if(seq[i] == 'F' || seq[i] == 'L' ||
           seq[i] == 'I' || seq[i] == 'V' ||
           seq[i] == 'W' || seq[i] == 'Y')
        {
            printf("*");
        }
    }
    printf("\n\n");

    count = len - w + 1;

    if(count <= 0)
    {
        printf("Sequence shorter than 20 amino acids\n");
    }

    for(i = 0; i < count; i++)
    {
        sum = 0;

        for(j = 0; j < w; j++)
        {
            sum = sum + h[seq[i+j] - 'A'];
        }

        avg[i] = sum / w;
    }

    for(n = 0; n < count; n++)
    {
        best = 0;

        for(i = 1; i < count; i++)
        {
            if(avg[i] > avg[best])
            {
                best = i;
            }
        }

        if(avg[best] < 0.65)
        {
            break;
        }

        printf("%d - %d (%f)\n",
               best + 1, best + w, avg[best]);

        for(k = best - w + 1; k <= best + w - 1; k++)
        {
            if(k >= 0 && k < count)
            {
                avg[k] = -1;
            }
        }
    }

}

