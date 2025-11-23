#include <memory.h> /* for memset */
#include "ergasia.h"

/* Default timeout can be changed using clnt_control() */
static struct timeval TIMEOUT = { 25, 0 };

float *
mx_1(arrays *argp, CLIENT *clnt)
{
    static float clnt_res;

    memset((char *)&clnt_res, 0, sizeof(clnt_res));
    if (clnt_call (clnt, MX,
        (xdrproc_t) xdr_arrays, (caddr_t) argp,
        (xdrproc_t) xdr_float, (caddr_t) &clnt_res,
        TIMEOUT) != RPC_SUCCESS) {
        return (NULL);
    }
    return (&clnt_res);
}

int *
intproxy_1(arrays *argp, CLIENT *clnt)
{
    static int clnt_res;

    memset((char *)&clnt_res, 0, sizeof(clnt_res));
    if (clnt_call (clnt, IntProXY,
        (xdrproc_t) xdr_arrays, (caddr_t) argp,
        (xdrproc_t) xdr_int, (caddr_t) &clnt_res,
        TIMEOUT) != RPC_SUCCESS) {
        return (NULL);
    }
    return (&clnt_res);
}

intpair *
medians_1(arrays *argp, CLIENT *clnt)
{
    static intpair clnt_res;

    memset((char *)&clnt_res, 0, sizeof(clnt_res));
    if (clnt_call (clnt, Medians,
        (xdrproc_t) xdr_arrays, (caddr_t) argp,
        (xdrproc_t) xdr_intpair, (caddr_t) &clnt_res,
        TIMEOUT) != RPC_SUCCESS) {
        return (NULL);
    }
    return (&clnt_res);
}

intpair1 *
rtable_1(rtable *argp, CLIENT *clnt)
{
    static intpair1 clnt_res;

    memset((char *)&clnt_res, 0, sizeof(clnt_res));
    if (clnt_call (clnt, Rtable,
        (xdrproc_t) xdr_rtable, (caddr_t) argp,
        (xdrproc_t) xdr_intpair1, (caddr_t) &clnt_res,
        TIMEOUT) != RPC_SUCCESS) {
        return (NULL);
    }
    return (&clnt_res);
}