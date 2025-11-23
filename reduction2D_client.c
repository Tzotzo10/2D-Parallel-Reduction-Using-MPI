#include "ergasia.h"
#include <stdio.h>
#include <stdlib.h>

void
ergasia_prog_1(char *host)
{
    CLIENT *clnt;
    float  *result_1;
    int  *result_2;
    intpair  *result_3;
    intpair1  *result_4;

    arrays  intproxy_1_arg;
    arrays  medians_1_arg;
    arrays  mx_1_arg;
    rtable  rtable_1_arg;

#ifndef DEBUG
    clnt = clnt_create (host, ERGASIA_PROG, ERGASIA_VERS, "udp");
    if (clnt == NULL) {
        clnt_pcreateerror (host);
        exit (1);
    }
#endif /* DEBUG */

    int epilogi;
    do {
        printf("Enter the number of function you want:\n1. Norm of X\n2. Inner product X·Y\n3. Mean of X and Y\n4. r*(X+Y) (elementwise)\n0. Exit\n");
        if (scanf("%d", &epilogi) != 1) { epilogi = 0; }
        if (epilogi == 0) break;

        int n;
        printf("Enter the number of elements (n)\n");
        if (scanf("%d", &n) != 1 || n <= 0) { printf("Invalid n\n"); continue; }

        int *X = NULL;
        int *Y = NULL;
        X = (int *) malloc(n * sizeof(int));
        if (epilogi != 1) {
            Y = (int *) malloc(n * sizeof(int));
        }

        if (epilogi == 1) { /* Norm of X */
            printf("Fill table X (n integers)\n");
            for (int i = 0; i < n; i++) scanf("%d", &X[i]);

            /* populate RPC argument */
            mx_1_arg.X.X_len = n;
            mx_1_arg.X.X_val = X;
            mx_1_arg.Y.Y_len = 0;
            mx_1_arg.Y.Y_val = NULL;
            mx_1_arg.n = n;

            result_1 = mx_1(&mx_1_arg, clnt);
            if (result_1 == (float *) NULL) {
                clnt_perror (clnt, "call failed");
            } else {
                printf("result: %f\n", *result_1);
            }
        }
        else if (epilogi == 2) { /* inner product */
            printf("Fill tables X and Y (n integers each)\n");
            for (int i = 0; i < n; i++) {
                printf("X[%d]: ", i); scanf("%d", &X[i]);
                printf("Y[%d]: ", i); scanf("%d", &Y[i]);
            }

            intproxy_1_arg.X.X_len = n;
            intproxy_1_arg.X.X_val = X;
            intproxy_1_arg.Y.Y_len = n;
            intproxy_1_arg.Y.Y_val = Y;
            intproxy_1_arg.n = n;

            result_2 = intproxy_1(&intproxy_1_arg, clnt);
            if (result_2 == (int *) NULL) {
                clnt_perror (clnt, "call failed");
            } else {
                printf("result: %d\n", *result_2);
            }
        }
        else if (epilogi == 3) { /* means */
            printf("Fill tables X and Y (n integers each)\n");
            for (int i = 0; i < n; i++) {
                printf("X[%d]: ", i); scanf("%d", &X[i]);
                printf("Y[%d]: ", i); scanf("%d", &Y[i]);
            }

            medians_1_arg.X.X_len = n;
            medians_1_arg.X.X_val = X;
            medians_1_arg.Y.Y_len = n;
            medians_1_arg.Y.Y_val = Y;
            medians_1_arg.n = n;

            result_3 = medians_1(&medians_1_arg, clnt);
            if (result_3 == (intpair *) NULL) {
                clnt_perror (clnt, "call failed");
            } else {
                printf("mean X = %f, mean Y = %f (length reported = %u)\n",
                       result_3->M.M_val[0], result_3->M.M_val[1], result_3->M.M_len);
            }
        }
        else if (epilogi == 4) { /* r*(X+Y) */
            float r;
            printf("Fill tables X and Y (n integers each)\n");
            for (int i = 0; i < n; i++) {
                printf("X[%d]: ", i); scanf("%d", &X[i]);
                printf("Y[%d]: ", i); scanf("%d", &Y[i]);
            }
            printf("Enter a floating number r\n");
            scanf("%f", &r);

            rtable_1_arg.arr = (struct arrays *) malloc(sizeof(struct arrays));
            rtable_1_arg.arr->X.X_len = n;
            rtable_1_arg.arr->X.X_val = X;
            rtable_1_arg.arr->Y.Y_len = n;
            rtable_1_arg.arr->Y.Y_val = Y;
            rtable_1_arg.arr->n = n;
            rtable_1_arg.r = r;

            result_4 = rtable_1(&rtable_1_arg, clnt);
            if (result_4 == (intpair1 *) NULL) {
                clnt_perror (clnt, "call failed");
            } else {
                for (unsigned int i = 0; i < result_4->D.D_len; i++) {
                    printf("D[%u] = %f\n", i, result_4->D.D_val[i]);
                }
            }
            free(rtable_1_arg.arr);
        }
        else {
            printf("Invalid choice\n");
        }

        if (X) free(X);
        if (Y) free(Y);

    } while (epilogi != 0);

#ifndef DEBUG
    clnt_destroy (clnt);
#endif /* DEBUG */
}

int
main (int argc, char *argv[])
{
    char *host;

    if (argc < 2) {
        printf ("usage: %s server_host\n", argv[0]);
        exit (1);
    }
    host = argv[1];
    ergasia_prog_1 (host);
    exit (0);
}