/* 
*  bignum data structure.
*  bigcell[BIGISZE]  array of 32bit integer.
*  big_pt0  pointer of free area.
*  each bignum   elementn ... element1,element0
*  Car-part of the cell has the pointer of MSB.
*  Cdr-part of then cell has the length
*  When free area becomes small, garbage collection moves living bignums
*  to the beginning of bigcell (see big_compact()).
*  
   bigcell[int]                  heap[cell structure]
   |                |           |          |
   |LSB  ^          |      |---<|BIGN(car) |
   |     |          |      |    |          |
   |MSB         <----------|    |          |
   |free area   | big_pt0       |          |


* NTT-Multiply
* bigcell 32bit integer -> radix 10^3 32bit integer
* bignum-x bignum-y     IFFT(FFT(x)*FFT(y)) -> bigcell 32bit integer(normalize) 
* integer data type uses 64bit integer. Because to avoid overflow in 32bit.
* It will be calculated correctly by multiplying by about 300000 digits.
* if comment out #define NTT, big_mult does not use NTT.
* 
* KARATSUBA-Multiply 
*    X = x1*b + x0
*    Y = y1*b + y0
*    z2 = x1 * y1
*    z0 = x0 * y0
*    z1 = z2 + z0 − (x1 − x0)*(y1 − y0)
*    Z = z2*b^2 + z1*b + z0  
*
* length(X)+length(Y) > 100 -> NTT-Multiplication algorithm
* length(X)+length(Y) > 20  -> KARATSUBA-Multiplication algorithm
* other case                -> Long division multiplication algorithm
*/

#define NTT 20
//#define KARATSUBA 20
// KARATSUBA is still buggy. not use.

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>
#include "eisl.h"

#define DEBUG error(RESOURCE_ERR,"debug",NIL,0);


int get_length(int x)
{
    return (GET_CDR(x));
}

void set_length(int x, int y)
{
    SET_CDR(x, y);
}

int get_pointer(int x)
{
    return (GET_CAR(x));
}

void set_pointer(int x, int y)
{
    SET_CAR(x, y);
}


int big_gc_limit = BIGSIZE / 2;	/* when big_pt0 is over this, invoke GC */

/* check that n elements can be used */
void big_reserve(long n)
{
    if ((long) big_pt0 + n >= BIGSIZE)
	error(RESOURCE_ERR, "bignum", NIL, 0);
}

static int big_lsb(int x)
{
    return (get_pointer(x) - get_length(x) + 1);
}

static int compare_lsb(const void *a, const void *b)
{
    int x = big_lsb(*(const int *) a);
    int y = big_lsb(*(const int *) b);

    return ((x > y) - (x < y));
}

/* move living bignums to the beginning of bigcell.
 * addr[] is n living bignum cells. some of them may share elements.
 */
void big_compact(int *addr, int n)
{
    int i, lsb, msb, end, shift, free_pt;

    qsort(addr, n, sizeof(int), compare_lsb);

    free_pt = 0;		/* next element to write */
    end = 0;			/* next of the last element already moved */
    shift = 0;
    for (i = 0; i < n; i++) {
	lsb = big_lsb(addr[i]);
	msb = get_pointer(addr[i]);
	if (lsb >= end) {	/* not shared */
	    shift = lsb - free_pt;
	    end = lsb;
	}
	while (end <= msb) {
	    bigcell[end - shift] = bigcell[end];
	    end++;
	}
	free_pt = end - shift;
	set_pointer(addr[i], msb - shift);
    }
    big_pt0 = free_pt;
    big_gc_limit = (big_pt0 < BIGSIZE / 4) ? BIGSIZE / 2
	: big_pt0 + (BIGSIZE - big_pt0) / 2;
}

int make_big(char *str)
{
    char integer[15];
    const char *bignum;
    int i, j, res, sign, len;

    /* check sign. do not modify str: it may be a string literal of compiled code */
    if (str[0] == '-')
	sign = -1;
    else
	sign = 1;
    /* skip sign */
    bignum = str;
    if (bignum[0] == '-' || bignum[0] == '+')
	bignum++;
    /* skip leading zero */
    while (bignum[0] == '0' && bignum[1] != NUL)
	bignum++;
    if (strlen(bignum) <= 9)
	return (make_int(sign * atoi(bignum)));
    /* length to check long data type */
    len = 0;
    big_reserve((long) strlen(bignum) / 9 + 2);
    /* generate bignum data cell */
    res = gen_big();

    i = (int) strlen(bignum) - 1;
    while (i >= 0) {
	if (i > 8) {
	    for (j = 8; j >= 0; j--) {
		integer[j] = bignum[i];
		i--;
	    }
	    integer[9] = NUL;
	    bigcell[big_pt0++] = atoi(integer);
	    len++;
	} else {
	    integer[i + 1] = NUL;
	    while (i >= 0) {
		integer[i] = bignum[i];
		i--;
	    }
	    bigcell[big_pt0++] = atoi(integer);
	    len++;
	}
    }

    if (len == 2) {
	long long int l, m;

	l = (long long int) bigcell[big_pt0 - 1] * BIGNUM_BASE;
	m = (long long int) bigcell[big_pt0 - 2];
	m = (l + m) * sign;
	SET_TAG(res, LONGN);
	SET_LONG(res, m);
	SET_AUX(res, clongnum);
	return (res);
    } else {
	SET_TAG(res, BIGN);
	set_pointer(res, big_pt0 - 1);
	set_length(res, len);
	set_sign(res, sign);
	SET_AUX(res, cbignum);
	return (res);
    }
}

void print_big(int x)
{
    int y, len;
    char tmp[64];
    char *outbuf = NULL;

    if (GET_OPT(output_stream) == EISL_OUTSTR) {
	outbuf = GET_NAME(output_stream);
    }

    if (get_sign(x) == -1) {
	if (outbuf) {
	    append_str(output_stream, "-");
	} else {
	    fputc('-', GET_PORT(output_stream));
	}
    }

    y = get_pointer(x);
    len = get_length(x);

    if (!outbuf) {
	fprintf(GET_PORT(output_stream), "%d", bigcell[y]);
    } else {
	sprintf(tmp, "%d", bigcell[y]);
	append_str(output_stream, tmp);
    }

    y--;
    len--;

    while (len > 0) {
	if (!outbuf) {
	    fprintf(GET_PORT(output_stream), "%09d", bigcell[y]);
	} else {
	    sprintf(tmp, "%09d", bigcell[y]);
	    append_str(output_stream, tmp);
	}
	y--;
	len--;
    }
}

int gen_big(void)
{
    int res;

    res = freshcell();
    SET_TAG(res, BIGN);
    SET_AUX(res, cbignum);
    return (res);
}

/* set sign */
void set_sign(int x, int y)
{
    SET_OPT(x, y);
}

/* get sign */
int get_sign(int x)
{
    return (GET_OPT(x));
}

int big_positivep(int x)
{
    if (get_sign(x) == 1)
	return (1);
    else
	return (0);
}

int big_negativep(int x)
{
    if (get_sign(x) == -1)
	return (1);
    else
	return (0);
}



int big_eqp(int x, int y)
{
    int len, pointerx, pointery;

    if (get_sign(x) != get_sign(y))
	return (0);
    else if (get_length(x) != get_length(y))
	return (0);

    len = get_length(x);
    pointerx = get_pointer(x);
    pointery = get_pointer(y);
    do {
	if (bigcell[pointerx] != bigcell[pointery])
	    return (0);

	pointerx--;
	pointery--;
	len--;
    }
    while (len > 0);

    return (1);

}


int big_abs_smallerp(int x, int y)
{
    int len1, len2, pointerx, pointery;

    len1 = get_length(x);
    len2 = get_length(y);

    if (len1 < len2)
	return (1);
    else if (len1 > len2)
	return (0);
    else {
	pointerx = get_pointer(x);
	pointery = get_pointer(y);
	do {
	    if (bigcell[pointerx] < bigcell[pointery])
		return (1);
	    if (bigcell[pointerx] > bigcell[pointery])
		return (0);

	    pointerx--;
	    pointery--;
	    len1--;
	}
	while (len1 > 0);
	return (0);
    }

}

int big_smallerp(int x, int y)
{

    if (big_positivep(x) && big_negativep(x))
	return (0);
    else if (big_negativep(x) && big_positivep(y))
	return (1);
    else if (big_positivep(x) && big_positivep(y))
	return (big_abs_smallerp(x, y));
    else if (big_negativep(x) && big_negativep(y))
	return (big_abs_smallerp(y, x));
    else
	return (0);

    return (0);
}




int big_int_to_big(int x)
{
    int res, y;

    big_reserve(1);
    y = GET_INT(x);
    bigcell[big_pt0++] = abs(y);
    res = gen_big();
    set_pointer(res, big_pt0 - 1);
    set_length(res, 1);
    if (y >= 0)
	set_sign(res, 1);
    else
	set_sign(res, -1);
    return (res);
}

int big_long_to_big(int x)
{
    int res, i2, i1;
    long long int l;

    big_reserve(2);
    l = GET_LONG(x);
    i2 = llabs(l) % BIGNUM_BASE;
    i1 = llabs(l) / BIGNUM_BASE;
    bigcell[big_pt0++] = i2;
    if (i1 != 0)
	bigcell[big_pt0++] = i1;
    res = gen_big();
    set_pointer(res, big_pt0 - 1);
    set_length(res, (i1 != 0) ? 2 : 1);
    if (l >= 0)
	set_sign(res, 1);
    else
	set_sign(res, -1);
    return (res);
}


int big_simplify(int x)
{
    int i1;
    long long int l, l1, l2;

    if (get_length(x) == 0) {
	return (make_int(0));
    } else if (get_length(x) == 1) {
	i1 = bigcell[get_pointer(x)];
	i1 = i1 * get_sign(x);
	return (make_int(i1));
    } else if (get_length(x) == 2) {
	l1 = bigcell[get_pointer(x)];
	l2 = bigcell[get_pointer(x) - 1];
	l = (l1 * BIGNUM_BASE + l2) * get_sign(x);
	return (make_long(l));
    } else
	return (x);
}

/* subtract n-cells
[dtMSB,dt1,dt2,dt3,dt4,dt5...,dtLSB,]
     |
     V
[dtMSB,dt1,dt2,...,dtLSB]<----n----->

Cut bignum data from right to left amout of n
*/
int big_shift_left(int x, int n)
{
    int res;

    if (zerop(x))
	return (x);
    res = gen_big();
    set_pointer(res, get_pointer(x));
    set_length(res, get_length(x) - n);
    set_sign(res, get_sign(x));

    return (res);

}

/* take n-cells
[dtMSB,dt1,dt2,dt3,dt4,dt5...,dtLSB,]
     |
     V
[dtMSB,dt1,dt2,...,dtLSB]
<----------n------------>

Take bignum data from left amout of n
*/

/* add n-zero-cells to x
[dtMSB,dt1,dt2,..,dtLSB]
   |
   V
[dtMSB,dt1,dt2,..,dtLSB,0,..,0]
add 0 amount of n
*/
int big_shift_right(int x, int n)
{
    int res, len, pointer;

    if (zerop(x))
	return (x);
    len = get_length(x);
    pointer = get_pointer(x) - len + 1;	// LSB
    big_reserve((long) len + n);
    res = gen_big();
    set_sign(res, get_sign(x));

    int i;
    for (i = 0; i < n; i++) {
	bigcell[big_pt0++] = 0;
    }
    for (i = 0; i < len; i++) {
	bigcell[big_pt0++] = bigcell[pointer + i];
    }

    set_pointer(res, big_pt0 - 1);
    set_length(res, len + n);
    return (res);
}

/*
[dtMSB,dt1,dt2,.,dtLSB]
   |
   V
[0,..,0,dtMSB,dt1,dt2,.,dtLSB]
supress 0 amount of n
*/

int big_zero_supress(int x, int n)
{
    int res, len, pointer;

    len = get_length(x);
    pointer = get_pointer(x) - len + 1;	// LSB
    big_reserve((long) get_length(x) + n + 1);
    res = gen_big();
    set_sign(res, get_sign(x));

    int i;
    for (i = 0; i < len; i++) {
	bigcell[big_pt0++] = bigcell[pointer + i];
    }
    for (i = 0; i < n; i++) {
	bigcell[big_pt0++] = 0;
    }

    set_pointer(res, big_pt0 - 1);
    set_length(res, len + n);
    return (res);
}

/* bignum area is managed by GC. there is no parmanent area now. */
int big_to_parmanent(int x)
{
    return (x);
}


int big_abs(int x)
{
    int res;

    res = gen_big();
    set_sign(res, 1);
    set_pointer(res, get_pointer(x));
    set_length(res, get_length(x));
    return (res);
}

int big_zerop(int x)
{
    int len, pointer;

    len = get_length(x);
    pointer = get_pointer(x);
    while (len > 0) {
	if (bigcell[pointer--] != 0)
	    return (0);
	len--;
    }
    return (1);
}

int big_plus(int arg1, int arg2)
{
    int res;

    res = UNDEF;
    if (big_positivep(arg1) && big_positivep(arg2)) {
	res = big_plus1(arg1, arg2);
	set_sign(res, 1);
    } else if (big_negativep(arg1) && big_negativep(arg2)) {
	res = big_plus1(arg1, arg2);
	set_sign(res, -1);
    } else if (big_positivep(arg1) && big_negativep(arg2)) {
	if (big_abs_smallerp(arg1, arg2)) {
	    res = big_minus1(arg2, arg1);
	    set_sign(res, -1);
	} else {
	    res = big_minus1(arg1, arg2);
	    set_sign(res, 1);
	}
    } else if (big_negativep(arg1) && big_positivep(arg2)) {
	if (big_abs_smallerp(arg1, arg2)) {
	    res = big_minus1(arg2, arg1);
	    set_sign(res, 1);
	} else {
	    res = big_minus1(arg1, arg2);
	    set_sign(res, -1);
	}
    }

    if (simp_flag)
	res = big_simplify(res);

    return (res);
}


int big_max(int x, int y)
{
    if (x > y)
	return (x);
    else
	return (y);
}

int big_plus1(int arg1, int arg2)
{
    int len1, len2, pointerx, pointery, c, len, res;

    len1 = get_length(arg1);
    len2 = get_length(arg2);
    pointerx = get_pointer(arg1) - len1 + 1;	//LSB
    pointery = get_pointer(arg2) - len2 + 1;	//LSB
    big_reserve((long) ((len1 > len2) ? len1 : len2) + 1);
    res = gen_big();
    set_sign(res, 1);
    c = 0;
    len = 0;
    do {
	int x, y, z, q;

	if (len1 > 0)
	    x = bigcell[pointerx];
	else
	    x = 0;

	if (len2 > 0)
	    y = bigcell[pointery];
	else
	    y = 0;

	z = x + y + c;
	c = z / BIGNUM_BASE;
	q = z % BIGNUM_BASE;
	bigcell[big_pt0++] = q;
	pointerx++;
	pointery++;
	len1--;
	len2--;
	len++;
    }
    while (len1 > 0 || len2 > 0);
    if (c != 0) {
	bigcell[big_pt0++] = c;
	len++;
    }
    set_pointer(res, big_pt0 - 1);
    set_length(res, len);
    return (res);
}


int big_minus(int arg1, int arg2)
{
    int res;

    res = UNDEF;
    if (big_positivep(arg1) && big_positivep(arg2)) {
	if (big_smallerp(arg1, arg2)) {
	    res = big_minus1(arg2, arg1);
	    set_sign(res, -1);
	} else {
	    res = big_minus1(arg1, arg2);
	    set_sign(res, 1);
	}
    } else if (big_positivep(arg1) && big_negativep(arg2)) {
	res = big_plus1(arg1, arg2);
	set_sign(res, 1);
    } else if (big_negativep(arg1) && big_positivep(arg2)) {
	res = big_plus1(arg1, arg2);
	set_sign(res, -1);
    } else if (big_negativep(arg1) && big_negativep(arg2)) {
	if (big_abs_smallerp(arg1, arg2)) {
	    res = big_minus1(arg2, arg1);
	    set_sign(res, 1);
	} else {
	    res = big_minus1(arg1, arg2);
	    set_sign(res, -1);
	}
    }
    if (simp_flag)
	res = big_simplify(res);

    return (res);
}


/* arg1 > arg2 */
int big_minus1(int arg1, int arg2)
{
    int len1, len2, pointerx, pointery, len, z, c, res;


    len1 = get_length(arg1);
    len2 = get_length(arg2);
    pointerx = get_pointer(arg1) - len1 + 1;	// LSB
    pointery = get_pointer(arg2) - len2 + 1;	// LSB
    big_reserve((long) ((len1 > len2) ? len1 : len2) + 1);
    res = gen_big();
    set_sign(res, 1);
    c = 0;
    len = 0;
    do {
	int x, y;

	if (len1 > 0)
	    x = bigcell[pointerx];
	else
	    x = 0;

	if (len2 > 0)
	    y = bigcell[pointery];
	else
	    y = 0;


	if ((x + c - y) < 0) {
	    z = (x + BIGNUM_BASE + c) - y;
	    c = -1;
	} else {
	    z = (x + c) - y;
	    c = 0;
	}
	bigcell[big_pt0++] = z;
	pointerx++;
	pointery++;
	len1--;
	len2--;
	len++;
    }
    while (len1 > 0 || len2 > 0);

    big_pt0--;
    while (bigcell[big_pt0] == 0 && len > 1) {
	big_pt0--;
	len--;
    }

    big_pt0++;
    set_pointer(res, big_pt0 - 1);
    set_length(res, len);
    return (res);
}



int big_mult(int arg1, int arg2)
{
    int res;

#ifdef NTT
    if (get_length(arg1) + get_length(arg2) > NTT)
	return (big_ntt_mult(arg1, arg2));
#endif

#ifdef KARATSUBA
    if (get_length(arg1) + get_length(arg2) > KARATSUBA)
	return (big_karatsuba_mult(arg1, arg2));
#endif


    res = UNDEF;
    if (big_positivep(arg1) && big_positivep(arg2)) {
	res = big_mult1(arg1, arg2);
	set_sign(res, 1);
    } else if (big_positivep(arg1) && big_negativep(arg2)) {
	res = big_mult1(arg1, arg2);
	set_sign(res, -1);
    } else if (big_negativep(arg1) && big_positivep(arg2)) {
	res = big_mult1(arg1, arg2);
	set_sign(res, -1);
    } else if (big_negativep(arg1) && big_negativep(arg2)) {
	res = big_mult1(arg1, arg2);
	set_sign(res, 1);
    }
    if (simp_flag) {
	res = big_simplify(res);
    }

    return (res);
}


int big_mult1(int arg1, int arg2)
{
    int res, len1, len2, pointery, len;
    long long int x, y, z, l1, l2, c;


    res = gen_big();
    len1 = get_length(arg1);
    len2 = get_length(arg2);
    len = len1 + len2;
    big_reserve((long) len + 2);
    set_sign(res, 1);

    /* clear area of calculate */
    int i, j;
    for (i = 0; i <= len; i++) {
	bigcell[i + big_pt0] = 0;
    }
    pointery = get_pointer(arg2) - len2 + 1;	//LSB
    for (j = 0; j < len2; j++) {
	int pointerx = get_pointer(arg1) - len1 + 1;	//LSB
	for (i = 0; i < len1; i++) {
	    x = (long long int) bigcell[pointerx + i];
	    y = (long long int) bigcell[pointery + j];
	    z = x * y;
	    l2 = z % BIGNUM_BASE;
	    l1 = z / BIGNUM_BASE;
	    l2 = l2 + (long long int) bigcell[big_pt0 + j + i];
	    if (l2 >= BIGNUM_BASE) {
		c = l2 / BIGNUM_BASE;
		l2 = l2 % BIGNUM_BASE;
	    } else {
		c = 0;
	    }
	    l1 = l1 + c + (long long int) bigcell[big_pt0 + j + i + 1];
	    bigcell[big_pt0 + j + i] = (int) l2;
	    bigcell[big_pt0 + j + i + 1] = (int) l1;
	}
    }

    big_pt0 = big_pt0 + len;

    while (bigcell[big_pt0] == 0 && len > 1) {
	big_pt0--;
	len--;
    }
    big_pt0++;
    set_pointer(res, big_pt0 - 1);
    set_length(res, len + 1);
    return (res);
}

static int big_divide_abs(int x, int y, bool rem);

int big_div(int arg1, int arg2)
{
    int res;

    res = big_divide_abs(arg1, arg2, false);
    set_sign(res, (get_sign(arg1) == get_sign(arg2)) ? 1 : -1);

    if (simp_flag)
	res = big_simplify(res);
    return (res);
}



/* number of limbs without leading zero */
static int big_real_length(int x)
{
    int pointer = get_pointer(x), len = get_length(x);

    while (len > 1 && bigcell[pointer] == 0) {
	pointer--;
	len--;
    }
    return (len);
}

/* |x| / |y| by Knuth, The art of computer programing, algorithm D.
 * return quotient (rem = false) or remainder (rem = true), sign is positive.
 * work area is allocated by malloc, so bigcell has only the result.
 */
static int big_divide_abs(int x, int y, bool rem)
{
    int n, m, i, j, len, res, lsbx, lsby;
    long long int d, t, borrow, carry, qhat, rhat;
    int *u, *v, *q;

    n = big_real_length(y);
    len = big_real_length(x);
    lsbx = get_pointer(x) - get_length(x) + 1;
    lsby = get_pointer(y) - get_length(y) + 1;
    m = (len >= n) ? len - n : 0;

    big_reserve((long) len + n + 2);
    u = (int *) calloc((size_t) len + n + 2, sizeof(int));	/* dividend -> remainder */
    v = (int *) calloc((size_t) n + 1, sizeof(int));	/* divisor */
    q = (int *) calloc((size_t) m + 1, sizeof(int));	/* quotient */
    if (u == NULL || v == NULL || q == NULL) {
	free(u);
	free(v);
	free(q);
	error(MALLOC_OVERF, "bignum div", NIL, 0);
    }

    /* normalize. MSB of divisor becomes BIGNUM_BASE/2 or greater */
    d = BIGNUM_BASE / ((long long int) bigcell[lsby + n - 1] + 1);
    carry = 0;
    for (i = 0; i < len; i++) {
	t = (long long int) bigcell[lsbx + i] * d + carry;
	u[i] = (int) (t % BIGNUM_BASE);
	carry = t / BIGNUM_BASE;
    }
    u[len] = (int) carry;
    carry = 0;
    for (i = 0; i < n; i++) {
	t = (long long int) bigcell[lsby + i] * d + carry;
	v[i] = (int) (t % BIGNUM_BASE);
	carry = t / BIGNUM_BASE;
    }

    if (n == 1) {		/* one limb */
	carry = 0;
	for (j = len; j >= 0; j--) {
	    t = carry * BIGNUM_BASE + u[j];
	    if (j <= m)
		q[j] = (int) (t / v[0]);
	    carry = t % v[0];
	    u[j] = 0;
	}
	u[0] = (int) carry;
    } else if (len >= n) {
	for (j = m; j >= 0; j--) {
	    t = (long long int) u[j + n] * BIGNUM_BASE + u[j + n - 1];
	    qhat = t / v[n - 1];
	    rhat = t % v[n - 1];
	    while (qhat >= BIGNUM_BASE ||
		   qhat * v[n - 2] > rhat * BIGNUM_BASE + u[j + n - 2]) {
		qhat--;
		rhat += v[n - 1];
		if (rhat >= BIGNUM_BASE)
		    break;
	    }
	    /* multiply and subtract */
	    borrow = 0;
	    carry = 0;
	    for (i = 0; i < n; i++) {
		t = qhat * v[i] + carry;
		carry = t / BIGNUM_BASE;
		t = (long long int) u[j + i] - (t % BIGNUM_BASE) - borrow;
		borrow = (t < 0);
		u[j + i] = (int) (borrow ? t + BIGNUM_BASE : t);
	    }
	    t = (long long int) u[j + n] - carry - borrow;
	    if (t < 0) {	/* qhat was too large by one, add back */
		qhat--;
		carry = 0;
		for (i = 0; i < n; i++) {
		    long long int w = (long long int) u[j + i] + v[i] + carry;

		    carry = (w >= BIGNUM_BASE);
		    u[j + i] = (int) (carry ? w - BIGNUM_BASE : w);
		}
		t += carry;
	    }
	    u[j + n] = (int) t;
	    q[j] = (int) qhat;
	}
    }

    if (rem) {			/* denormalize remainder */
	carry = 0;
	for (i = n - 1; i >= 0; i--) {
	    t = carry * BIGNUM_BASE + u[i];
	    u[i] = (int) (t / d);
	    carry = t % d;
	}
	len = n;
    } else
	len = m + 1;

    res = gen_big();
    set_sign(res, 1);
    for (i = 0; i < len; i++)
	bigcell[big_pt0 + i] = rem ? u[i] : q[i];
    free(u);
    free(v);
    free(q);
    while (len > 1 && bigcell[big_pt0 + len - 1] == 0)
	len--;
    set_pointer(res, big_pt0 + len - 1);
    set_length(res, len);
    big_pt0 = big_pt0 + len;
    return (res);
}

/* sign of the remainder is the sign of dividend */
int big_remainder(int arg1, int arg2)
{
    int res;

    res = big_divide_abs(arg1, arg2, true);
    set_sign(res, get_sign(arg1));
    return (big_simplify(res));
}


int big_big_to_flt(int x)
{
    /* Each bigcell holds nine decimal digits. Round only once in strtod. */
    enum { max_cells = DBL_MAX_10_EXP / 9 + 1 };
    char buf[9 * max_cells + 2], *p = buf;
    int pointer = get_pointer(x);
    int len = get_length(x);

    if (len > max_cells)
	return (make_flt(get_sign(x) < 0 ? -HUGE_VAL : HUGE_VAL));

    if (get_sign(x) < 0)
	*p++ = '-';
    while (len > 0) {
	snprintf(p, 10, "%09d", bigcell[pointer--]);
	p += 9;
	len--;
    }
    *p = NUL;
    return (make_flt(strtod(buf, NULL)));
}


int big_big_to_str(int x)
{
    int y, len;
    char str[STRSIZE], substr[20];

    memset(str, 0, sizeof(str));
    if (get_sign(x) == -1) {
	sprintf(substr, "%c", '-');
	strcat(str, substr);
    }
    y = get_pointer(x);		/* get pointer of bigcell */
    len = get_length(x);	/* get length of bignum */
    sprintf(substr, "%d", bigcell[y]);
    strcat(str, substr);
    y--;
    len--;

    do {
	sprintf(substr, "%09d", bigcell[y]);
	strcat(str, substr);
	y--;
	len--;
    }
    while (len > 0);

    return (make_str(str));
}



/* bignum remainder of bignum and int */
int big_remainder_i(int x, int y)
{
    int abs, pointer, len, sign1;
    long long int j, r;

    abs = big_abs(x);
    pointer = get_pointer(abs);
    len = get_length(abs);
    sign1 = get_sign(x);

    j = GET_INT(y);
    if (j < 0)
	j = llabs(j);

    r = 0;

    do {
	long long int i;

	i = bigcell[pointer];
	i = i + r * BIGNUM_BASE;
	if (i >= j)
	    r = i % j;
	else
	    r = i + r;
	pointer--;
	len--;
    }
    while (len > 0);
    return (make_int((int) r * sign1));
}

int big_div_i(int x, int y)
{
    int res, pointer, msb, len, n, sign1, sign2;
    long long int j, r, q;


    res = gen_big();
    len = n = get_length(x);
    big_reserve((long) len + 2);
    msb = get_pointer(big_abs(x));
    sign1 = get_sign(x);

    j = GET_INT(y);
    if (j < 0) {
	j = llabs(j);
	sign2 = -1;
    } else {
	sign2 = 1;
    }

    r = 0;

    big_pt0 = big_pt0 + len;
    pointer = big_pt0;
    do {
	long long int i;

	i = bigcell[msb];
	i = i + r * BIGNUM_BASE;
	if (i >= j) {
	    r = i % j;
	    q = i / j;
	    bigcell[pointer--] = (int) q;
	} else {
	    r = i + r;
	    bigcell[pointer--] = 0;
	}
	msb--;
	n--;
    }
    while (n > 0);
    while (bigcell[big_pt0] == 0 && len > 1) {
	big_pt0--;
	len--;
    }
    big_pt0++;
    set_pointer(res, big_pt0 - 1);
    set_length(res, len);
    set_sign(res, sign1 * sign2);
    if (simp_flag)
	res = big_simplify(res);
    return (res);
}

/* multple of bignum and int */
int big_mult_i(int x, int y)
{
    int res, len, pointer, n, sign1, sign2;
    long long int j, c;


    res = gen_big();
    len = n = get_length(x);
    big_reserve((long) len + 2);
    pointer = get_pointer(x) - len + 1;	//LSB
    sign1 = get_sign(x);

    j = GET_INT(y);
    if (j < 0) {
	j = llabs(j);
	sign2 = -1;
    } else {
	sign2 = 1;
    }

    c = 0;

    do {
	long long int i, z;

	i = bigcell[pointer];
	z = i * j + c;
	if (z >= BIGNUM_BASE) {
	    c = z / BIGNUM_BASE;
	    z = z % BIGNUM_BASE;

	    bigcell[big_pt0++] = (int) z;
	} else {
	    c = 0;
	    bigcell[big_pt0++] = (int) z;
	}
	pointer++;
	len--;
    }
    while (len > 0);

    bigcell[big_pt0] = (int) c;
    len = n + 1;
    while (bigcell[big_pt0] == 0 && len > 1) {
	big_pt0--;
	len--;
    }
    big_pt0++;

    set_pointer(res, big_pt0 - 1);
    set_length(res, len);
    set_sign(res, sign1 * sign2);
    res = big_simplify(res);
    return (res);
}



/*
* ---------------FFT/NTT----------------------
* FFT with number theory transformation(NTT) for fast multiplication.
* One big cell is decomposed into 3 NTT data.
* Multipliers and multipliers are stored as follows.

  nttx[0]     0  
  nttx[1]     123
  ...         456
  nttx[n/2-1] 789
  nttx[n/2]   0
  ...         0
  nttx[n-1]   0 

* Number data is stored in the first half. The remaining area is filled with 0.
* rest half of the area is filled with 0 to avoid cyclic calculation.

* One NTT DATA is 3 digits in decimal notation.
* It contains 0 ~ 999 data. The data is the remainder of the prime number P.
* It can be stored in 32bit itself, but it is stored in 64bit because it is necessary to calculate the remainder by multiplication.
* At maximum, 999 * 2 ^ 18 (261881856) can be stored in one NTT cell as a remainder of the prime number P.
* NTT is a forward calculation. INTT is the inverse map. 
* Each calculates nttx [] as a vector and returns a value with ntty [] as a vector.
* ntt_set_w_factor calculates the rotation factor in advance and saves it in ntt_factor[][].
* Save the forward rotation factor in ntt_factor [i][0]. Save the rotation factor for inverse mapping in ntt_factor [i][1].
*/
#define NTTSIZE 262144		// 2^18
#define P 1541406721		//prime-number 5880*2^18+1
#define OMEGA 103		//primitive-root (mod P)
long long int nttx[NTTSIZE], ntty[NTTSIZE], nttz[NTTSIZE];	// data area ntty=ntt(nttx),ntty=intt(nttx), nttz is to save data.
long long int ntt_factor[NTTSIZE][2];
int ntti[NTTSIZE];		// index of bit-reversal

/* return size of binary. e.g. 7=111 3bit */
int get_bit(int n)
{
    int bit;

    bit = 0;
    while (n >= 2) {
	n = n / 2;
	bit++;
    }
    return (bit);
}

/* return reversed bit number. e.g.  6=110 -> 011=3 */
int bit_reverse(long long int n, int bit)
{
    int binary[32], i;


    for (i = 0; i < bit; i++) {
	binary[i] = n % 2;
	n = n / 2;
    }

    n = 0;
    for (i = 0; i < bit; i++) {
	n = binary[i] + n * 2;
    }

    return (n);
}

/* save index of bit-reverse */
void ntt_set_bit_reverse(long long int n)
{
    int i, bit;

    bit = get_bit(n);
    for (i = 0; i < n; i++) {
	ntti[i] = bit_reverse(i, bit);
    }
}

/* exponentation x^y (mod z). see SICP */
long long int expmod(long long int x, int y, long long int z)
{
    long long int res, p;

    res = 1;
    p = x;
    while (y > 0) {
	if ((y % 2) == 0) {
	    p = (p * p) % z;
	    y = y / 2;
	} else {
	    res = (res * p) % z;
	    y = y - 1;
	}
    }
    return (res);
}

/* x+y (mod P) */
long long int plusmod(long long int x, long long int y)
{
    return ((x + y) % P);
}

/* x*y (mod P) */
long long int multmod(long long int x, long long int y)
{
    return ((x * y) % P);
}

/* x-y (mod P) */
long long int minusmod(long long int x, long long int y)
{
    return ((x - y + P) % P);
}


void ntt_set_w_factor(int n)
{
    int i, base, base_inv;

    base = expmod(OMEGA, NTTSIZE / n, P);
    base_inv = expmod(base, P - 2, P);
    ntt_factor[0][0] = 1;
    ntt_factor[0][1] = 1;
    for (i = 1; i < n; i++) {
	ntt_factor[i][0] = multmod(ntt_factor[i - 1][0], base);
	ntt_factor[i][1] = multmod(ntt_factor[i - 1][1], base_inv);
    }

}


void ntt1(int n, int h, int pos, int index)
{
    if (h == 0) {
	return;
    } else {
	/* recursion */
	ntt1(n, h / 2, pos, index);
	ntt1(n, h / 2, pos + h, index);
    }
    int i, r;
    r = (n / 2) / h;		/* Adjustment ratio with the original */
    for (i = 0; i < h; i++) {
	long long int temp = plusmod(ntty[pos + i],
				     multmod(ntt_factor[i * r][index],
					     ntty[pos + h + i]));
	ntty[pos + h + i] =
	    plusmod(ntty[pos + i],
		    multmod(ntt_factor[(i + h) * r][index],
			    ntty[pos + h + i]));
	ntty[pos + i] = temp;
    }

}

void ntt(int n)
{
    int i;
    for (i = 0; i < n; i++) {
	ntty[ntti[i]] = nttx[i];
    }
    ntt1(n, n / 2, 0, 0);	/* n,n/1,0=start-position of vector,0=base-index for forward */

}


void intt(int n)
{
    long long int n_inv;

    int i;
    for (i = 0; i < n; i++) {
	ntty[ntti[i]] = nttx[i];
    }
    ntt1(n, n / 2, 0, 1);	/* n,n/1,0=start-position of vector,1=base-index for inverse */
    n_inv = expmod(n, P - 2, P);	/* n_env is 1/n (mod P). inverse is 1/nΣ... */
    for (i = 0; i < n; i++) {
	ntty[i] = (ntty[i] * n_inv) % P;
    }
}


/* -------mult with NTT------- */
int big_ntt_mult(int x, int y)
{
    int pointer, lenx, leny, max_len, ans_len, i, n, half, res;

    lenx = get_length(x);
    leny = get_length(y);
    if (lenx >= leny) {
	max_len = lenx;
    } else {
	max_len = leny;
    }

    ans_len = lenx + leny + 1;
    if (ans_len * 2 * 3 > NTTSIZE)
	error(RESOURCE_ERR, "ntt-mult", make_int(ans_len), 0);

    big_reserve((long) ans_len + 2);

    /* prepare NTT data. datasize is twice of max_len
     * Each one bigcell needs 3 NTT data.  n= 2^x >= max_len*2*3
     */
    n = 1;
    while ((max_len * 2 * 3) > n) {
	n = 2 * n;
    }
    ntt_set_bit_reverse(n);
    ntt_set_w_factor(n);

    /* ------ntt(x)----- */
    for (i = 0; i < NTTSIZE; i++) {
	nttx[i] = 0;
    }

    pointer = get_pointer(x) - lenx + 1;	//LSB
    half = n / 2 - 1;

    for (i = 0; i < lenx; i++) {
	/* one bigcell separate to three NTT data. NTTBASE is 1000 */
	nttx[half - (3 * i)] = bigcell[pointer + i] % NTTBASE;
	nttx[half - (3 * i + 1)] =
	    (bigcell[pointer + i] / NTTBASE) % NTTBASE;
	nttx[half - (3 * i + 2)] =
	    bigcell[pointer + i] / (NTTBASE * NTTBASE);
    }

    ntt(n);
    /* save to nttz[] */
    for (i = 0; i < n; i++) {
	nttz[i] = ntty[i];
    }


    /* -----ntt(y)-------- */
    for (i = 0; i < NTTSIZE; i++) {
	nttx[i] = 0;
    }

    pointer = get_pointer(y) - leny + 1;	//LSB
    for (i = 0; i < leny; i++) {
	nttx[half - (3 * i)] = bigcell[pointer + i] % NTTBASE;
	nttx[half - (3 * i + 1)] =
	    (bigcell[pointer + i] / NTTBASE) % NTTBASE;
	nttx[half - (3 * i + 2)] =
	    bigcell[pointer + i] / (NTTBASE * NTTBASE);
    }

    ntt(n);

    /* ----mult--------- */
    for (i = 0; i < n; i++) {
	nttx[i] = multmod(ntty[i], nttz[i]);
    }

    /* ---inverse NTT--- */
    intt(n);

    /* ---generate-answer */
    res = gen_big();
    set_sign(res, get_sign(x) * get_sign(y));
    for (i = 0; i < ans_len; i++) {
	bigcell[big_pt0 + i] = 0;
    }

    /* normalize */
    int carry;
    n = n - 2;
    carry = 0;
    for (i = 0; i < ans_len; i++) {
	int pool = ((int) ntty[n - (3 * i)] + carry) % NTTBASE;
	carry = ((int) ntty[n - (3 * i)] + carry) / NTTBASE;
	pool =
	    pool +
	    (((int) ntty[n - (3 * i + 1)] + carry) % NTTBASE) * NTTBASE;
	carry = ((int) ntty[n - (3 * i + 1)] + carry) / NTTBASE;
	pool =
	    pool +
	    (((int) ntty[n - (3 * i + 2)] +
	      carry) % NTTBASE) * (NTTBASE * NTTBASE);
	carry = ((int) ntty[n - (3 * i + 2)] + carry) / NTTBASE;
	bigcell[big_pt0++] = pool;
    }

    /* zero cut */
    big_pt0--;
    while (bigcell[big_pt0] == 0 && ans_len > 0) {
	big_pt0--;
	ans_len--;
    }

    big_pt0++;
    set_pointer(res, big_pt0 - 1);
    set_length(res, ans_len);
    return (res);
}



/*
 * multiplication with karatsuba method
 *    X = x1*b + x0
 *    Y = y1*b + y0
 *    z2 = x1 * y1
 *    z0 = x0 * y0
 *    z1 = z2 + z0 − (x1 − x0)*(y1 − y0)
 *    Z = z2*b^2 + z1*b + z0  
*/


int big_first_half(int x)
{
    int pointer, len, res;

    pointer = get_pointer(x);
    len = get_length(x);

    len = len / 2;
    res = gen_big();
    set_pointer(res, pointer);
    set_length(res, len);
    set_sign(res, get_sign(x));
    return (res);
}

int big_second_half(int x)
{
    int pointer, len, res;

    pointer = get_pointer(x);
    len = get_length(x);

    len = len / 2;
    pointer = pointer - len;
    res = gen_big();
    set_pointer(res, pointer);
    set_length(res, len);
    set_sign(res, get_sign(x));
    return (res);
}

/* buggy
int big_karatsuba_mult1(int x, int y)
{
    int len;

    len = get_length(x);
    if (len < 10)
	return (big_mult(x, y));
    else {
	simp_flag = 0;
	int x1 = big_first_half(x);
	int x0 = big_second_half(x);
	int y1 = big_first_half(y);
	int y0 = big_second_half(y);
	int z2 = big_karatsuba_mult1(x1, y1);
	int z0 = big_karatsuba_mult1(x0, y0);
	// z1 := z2 + z0 - (x1 - x0)*(y1 - y0) 
	int z1 = minus(plus(z2, z0), mult(minus(x1, x0), minus(y1, y0)));
	// Z = z2*b^2 + z1*b + z0 
	simp_flag = 1;
	int z = plus(plus(big_shift_right(z2, len),
			  big_shift_right(z1, len / 2)),
		     z0);
	return (z);
    }
}

int big_karatsuba_mult(int x, int y)
{
    int lenx, leny, max_len, n, x1, y1, ans_len, res;

    lenx = get_length(x);
    leny = get_length(y);
    if (lenx >= leny) {
	max_len = lenx;
    } else {
	max_len = leny;
    }

    n = 1;
    while (max_len > n) {
	n = 2 * n;
    }

    x1 = big_zero_supress(x, n - lenx);
    y1 = big_zero_supress(y, n - leny);

    // karatuba recursion 
    res = big_karatsuba_mult1(x1, y1);
    ans_len = get_length(res);

    // zero cut 
    big_pt0--;
    while (bigcell[big_pt0] == 0 && ans_len > 0) {
	big_pt0--;
	ans_len--;
    }

    big_pt0++;
    set_pointer(res, big_pt0 - 1);
    set_length(res, ans_len);
    return (res);

}
*/
