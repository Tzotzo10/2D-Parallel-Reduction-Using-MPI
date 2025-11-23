#ifndef _ERGASIA_H_RPCGEN
#define _ERGASIA_H_RPCGEN

#include <rpc/rpc.h>

#ifdef __cplusplus
extern "C" {
#endif

/* arrays: contains X and Y variable-length arrays and an integer n */
struct arrays {
    struct {
        u_int X_len;
        int *X_val;
    } X;
    struct {
        u_int Y_len;
        int *Y_val;
    } Y;
    int n;
};
typedef struct arrays arrays;

/* rtable holds pointer to arrays and a float r */
struct rtable {
    struct arrays *arr;
    float r;
};
typedef struct rtable rtable;

/* intpair: returns an array M (length in M_len) of floats */
struct intpair {
    struct {
        u_int M_len;
        float *M_val;
    } M;
};
typedef struct intpair intpair;

/* intpair1: returns an array D (length in D_len) of floats */
struct intpair1 {
    struct {
        u_int D_len;
        float *D_val;
    } D;
};
typedef struct intpair1 intpair1;

#define ERGASIA_PROG 0x23451111
#define ERGASIA_VERS 1

#if defined(__STDC__) || defined(__cplusplus)
#define MX 1
extern  float * mx_1(arrays *, CLIENT *);
extern  float * mx_1_svc(arrays *, struct svc_req *);
#define IntProXY 2
extern  int * intproxy_1(arrays *, CLIENT *);
extern  int * intproxy_1_svc(arrays *, struct svc_req *);
#define Medians 3
extern  intpair * medians_1(arrays *, CLIENT *);
extern  intpair * medians_1_svc(arrays *, struct svc_req *);
#define Rtable 4
extern  intpair1 * rtable_1(rtable *, CLIENT *);
extern  intpair1 * rtable_1_svc(rtable *, struct svc_req *);
extern int ergasia_prog_1_freeresult (SVCXPRT *, xdrproc_t, caddr_t);

#else /* K&R C */
#define MX 1
extern  float * mx_1();
extern  float * mx_1_svc();
#define IntProXY 2
extern  int * intproxy_1();
extern  int * intproxy_1_svc();
#define Medians 3
extern  intpair * medians_1();
extern  intpair * medians_1_svc();
#define Rtable 4
extern  intpair1 * rtable_1();
extern  intpair1 * rtable_1_svc();
extern int ergasia_prog_1_freeresult ();
#endif /* K&R C */

/* the xdr functions */

#if defined(__STDC__) || defined(__cplusplus)
extern  bool_t xdr_arrays (XDR *, arrays*);
extern  bool_t xdr_rtable (XDR *, rtable*);
extern  bool_t xdr_intpair (XDR *, intpair*);
extern  bool_t xdr_intpair1 (XDR *, intpair1*);

#else /* K&R C */
extern bool_t xdr_arrays ();
extern bool_t xdr_rtable ();
extern bool_t xdr_intpair ();
extern bool_t xdr_intpair1 ();

#endif /* K&R C */

#ifdef __cplusplus
}
#endif

#endif /* !_ERGASIA_H_RPCGEN */