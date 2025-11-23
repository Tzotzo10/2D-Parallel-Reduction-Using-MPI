#include "ergasia.h"

bool_t
xdr_arrays (XDR *xdrs, arrays *objp)
{
    if (!xdr_array(xdrs, (char **)&objp->X.X_val, &objp->X.X_len,
                   ~0, sizeof(int), (xdrproc_t) xdr_int))
        return FALSE;
    if (!xdr_array(xdrs, (char **)&objp->Y.Y_val, &objp->Y.Y_len,
                   ~0, sizeof(int), (xdrproc_t) xdr_int))
        return FALSE;
    if (!xdr_int(xdrs, &objp->n))
        return FALSE;
    return TRUE;
}

bool_t
xdr_rtable (XDR *xdrs, rtable *objp)
{
    if (!xdr_pointer(xdrs, (char **)&objp->arr, sizeof(arrays),
                     (xdrproc_t) xdr_arrays))
        return FALSE;
    if (!xdr_float(xdrs, &objp->r))
        return FALSE;
    return TRUE;
}

bool_t
xdr_intpair (XDR *xdrs, intpair *objp)
{
    if (!xdr_array(xdrs, (char **)&objp->M.M_val, &objp->M.M_len,
                   ~0, sizeof(float), (xdrproc_t) xdr_float))
        return FALSE;
    return TRUE;
}

bool_t
xdr_intpair1 (XDR *xdrs, intpair1 *objp)
{
    if (!xdr_array(xdrs, (char **)&objp->D.D_val, &objp->D.D_len,
                   ~0, sizeof(float), (xdrproc_t) xdr_float))
        return FALSE;
    return TRUE;
}