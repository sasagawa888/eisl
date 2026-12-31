/*
 * dynamic link for compiled code
 * <dynamic linking mechanism>
 * f_load calls dynamic_link when it receives file with extension o.
 * fast.h header file has dynamically linked code. 
 * compiler uses it to generate compiled code. 
 * compiled lisp code is dynamically linkable code.
 */


#include <ctype.h>
#include <stdint.h>
#include <stdlib.h>
#include <dlfcn.h>
#include "eisl.h"


static void *hmod;

/*
 * dynamic-link functions
 * compiled code link following functions
 */
typedef void (*initdeftfunc_t)(tfunc);
typedef void (*voidfunc_t)(void);

typedef int (*initfunc0)(int, fn0);
typedef int (*initfunc1)(int, fn1);
typedef int (*initfunc2)(int, fn2);
typedef int (*initfunc3)(int, fn3);
typedef int (*initfunc4)(int, fn4);
typedef int (*initfunc5)(int, fn5);
typedef int (*initfunc6)(int, fn6);
typedef int (*initfunc7)(int, fn7);
typedef int (*initfunc8)(int, fn8);

void dynamic_link(int x)
{
    char *str;
    initfunc0 init_f0;
    initfunc1 init_f1;
    initfunc2 init_f2;
    initfunc3 init_f3;
    initfunc4 init_f4;
    initfunc5 init_f5;
    initfunc6 init_f6;
    initfunc7 init_f7;
    initfunc8 init_f8;
    initdeftfunc_t init_deftfunc;
    voidfunc_t init_tfunctions, init_declare;

    if (eisl_strchr(GET_NAME(x), '/') != 0) {
	str = eisl_strdup(GET_NAME(x));
    } else {
	str = eisl_strcat("./", GET_NAME(x));
    }

    hmod = dlopen(str, RTLD_LAZY);

    free(str);
    if (hmod == NULL)
	error(ILLEGAL_ARGS, "load", x, 0);

    init_f0 = (initfunc0) dlsym(hmod, "init0");
    init_f1 = (initfunc1) dlsym(hmod, "init1");
    init_f2 = (initfunc2) dlsym(hmod, "init2");
    init_f3 = (initfunc3) dlsym(hmod, "init3");
    init_f4 = (initfunc4) dlsym(hmod, "init4");
    init_f5 = (initfunc5) dlsym(hmod, "init5");
    init_f6 = (initfunc6) dlsym(hmod, "init6");
    init_f7 = (initfunc7) dlsym(hmod, "init7");
    init_f8 = (initfunc8) dlsym(hmod, "init8");
    init_deftfunc = (initdeftfunc_t) dlsym(hmod, "init_deftfunc");
    init_tfunctions = (voidfunc_t) dlsym(hmod, "init_tfunctions");
    init_declare = (voidfunc_t) dlsym(hmod, "init_declare");


    /* argument-0 type */
    init_f0(GBC_IDX, gbc);
    init_f0(GETDYNPT_IDX, get_dynpt);
    init_f0(GET_ERROR_HANDLER_IDX, get_error_handler);
    init_f0(GET_ERROR_FLAG_IDX, get_error_flag);
    init_f0(RESTORE_ERROR_HANDLER_IDX, restore_error_handler);
    init_f0(WAIT_PARA_IDX, wait_para);
    init_f0(JUMP_TO_REPL_IDX, jump_to_repl);
    init_f0(CLEAR_CHILD_SIGNAL_IDX, clear_child_signal);
    init_f0(GETCUNWINDPT_IDX, get_cunwind_pt);

    /* argument-1 type */
    init_f1(CAR_IDX, car);
    init_f1(CDR_IDX, cdr);
    init_f1(CADR_IDX, cadr);
    init_f1(CADDR_IDX, caddr);
    init_f1(CAAR_IDX, caar);
    init_f1(CADAR_IDX, cadar);
    init_f1(LIST1_IDX, list1);
    init_f1(AUX_IDX, get_aux);
    init_f1(LENGTH_IDX, fast_length);
    init_f1(SUBRP_IDX, subrp);
    init_f1(FSUBRP_IDX, fsubrp);
    init_f1(FUNCTIONP_IDX, functionp);
    init_f1(MACROP_IDX, macrop);
    init_f1(INTEGERP_IDX, integerp);
    init_f1(LONGNUMP_IDX, longnump);
    init_f1(BIGNUMP_IDX, bignump);
    init_f1(GETINT_IDX, get_int);
    init_f1(MAKEINT_IDX, make_int);
    init_f1(MAKEINTLONG_IDX, make_int_long);
    init_f1(VECTOR_IDX, vector);
    init_f1(FASTCAR_IDX, fast_car);
    init_f1(FASTCDR_IDX, fast_cdr);
    init_f1(GETOPT_IDX, get_opt);
    init_f1(GETPROP_IDX, get_prop);
    init_f1(SETDYNPT_IDX, set_dynpt);
    init_f1(SETCATCHSYMBOLS_IDX, set_catch_symbols);
    init_f1(BIGNTOPARMANENT_IDX, big_to_parmanent);
    init_f1(SET_ERROR_HANDLER_IDX, set_error_handler);
    init_f1(SET_ERROR_FLAG_IDX, set_error_flag);
    init_f1(PPOP_IDX, pop);
    init_f1(PARGPOP_IDX, arg_pop);
    init_f1(PSHELTERPOP_IDX, shelter_pop);
    init_f1(GETSHELTERPT_IDX, get_shelter_pt);
    init_f1(SETCUNWINDPT_IDX, set_cunwind_pt);
    init_f1(EVAL_PARA_IDX, eval_para);
    init_f1(GET_PARA_OUTPUT_IDX, get_para_output);
    init_f1(SEXP_TO_STR_IDX, sexp_to_str);
    init_f1(STR_TO_SEXP_IDX, str_to_sexp);
    init_f1(READ_FROM_PIPE_IDX, read_from_pipe);
    init_f1(KILL_REST_PROCESS_IDX, kill_rest_process);
    init_f1(READ_FROM_PIPE_PART_IDX, read_from_pipe_part);
    init_f1(CHECKGBC_IDX, check_gbc);
    init_f1(RECEIVE_FROM_CHILD_IDX, receive_from_child);
    init_f1(WAIT_ALL_IDX, wait_all);
    init_f1(WAIT_AND_IDX, wait_and);
    init_f1(WAIT_OR_IDX, wait_or);
    init_f1(CLEAR_PARENT_BUFFER_IDX, clear_parent_buffer);
    init_f1(PRINT_IDX, eisl_print);

    /* argument-2 type */
    /* compiler generate should generate following code while in plet compile
     * *plet(*arg){
     * Fsetdynenv(x,y,cellarg->th)
     }
     * compile set flag while compiling plet. and generate Pthread code.
     */

    init_f2(MAKE_CLOSURE_IDX, make_closure);
    init_f2(CONS_IDX, cons);
    init_f2(NTH_IDX, nth);
    init_f2(SETCAR_IDX, set_car);
    init_f2(SETCDR_IDX, set_cdr);
    init_f2(SETAUX_IDX, set_aux);
    init_f2(SETOPT_IDX, set_opt);
    init_f2(LIST2_IDX, list2);
    init_f2(NTHCDR_IDX, nth_cdr);
    init_f2(PLUS_IDX, plus);
    init_f2(MINUS_IDX, minus);
    init_f2(MULT_IDX, mult);
    init_f2(QUOTIENT_IDX, quotient);
    init_f2(REMAINDER_IDX, s_remainder);
    init_f2(DIVIDE_IDX, divide);
    init_f2(EQP_IDX, eqp);
    init_f2(EQLP_IDX, eqlp);
    init_f2(NUMEQP_IDX, numeqp);
    init_f2(SMALLERP_IDX, smallerp);
    init_f2(EQSMALLERP_IDX, eqsmallerp);
    init_f2(GREATERP_IDX, greaterp);
    init_f2(EQGREATERP_IDX, eqgreaterp);
    init_f2(MEMBER_IDX, member);
    init_f2(CONVERT_IDX, convert);
    init_f2(ARRAY_IDX, array);
    init_f2(SETPROP_IDX, set_prop);
    init_f2(ADAPTP_IDX, a_adaptp);
    init_f2(MATCHP_IDX, a_matchp);
    init_f2(ILOSERR_IDX, ILOSerror);
    init_f2(PFINDENV_IDX, find_env);
    init_f2(PFINDDYN_IDX, find_dyn);
    init_f2(PARGPUSH_IDX, arg_push);
    init_f2(PEVAL_IDX, eval);
    init_f2(PPUSH_IDX, push);
    init_f2(PSHELTERPUSH_IDX, shelter_push);
    init_f2(SETSHELTERPT_IDX, set_shelter_pt);
    init_f2(WRITE_TO_PIPE_IDX, write_to_pipe);
    init_f2(SEND_TO_CHILD_IDX, send_to_child);


    /* argument-1 string type */
    init_f3(MAKESTR_IDX, (fn3) make_str);
    init_f3(MAKESYM_IDX, (fn3) make_sym);
    init_f3(MAKECHAR_IDX, (fn3) make_char);
    init_f3(MAKESTRFLT_IDX, (fn3) make_str_flt);
    init_f3(MAKEBIG_IDX, make_big);
    init_f3(MAKESTRLONG_IDX, (fn3) make_str_long);
    init_f3(MAKEFASTSTRLONG_IDX, (fn3) make_fast_str_long);
    init_f3(CUNWINDPUSH_IDX, cunwind_push);
    init_f3(CUNWINDSTART_IDX, cunwind_start);
    init_f3(CUNWINDGO_IDX, cunwind_go);
    init_f3(CUNWINDPENDING_IDX, cunwind_pending);
    init_f3(IGNOREPUSH_IDX, ignore_push);
    init_f3(IGNOREPOP_IDX, ignore_pop);
    init_f3(IGNORERESTORE_IDX, ignore_restore);

    /* argument-1 long long int type */
    init_f4(GETLONG_IDX, get_long);

    /* argument-3 type */
    init_f5(STRINGSET_IDX, string_set);
    init_f5(ARRAYSET_IDX, array_set);
    init_f5(MEMBER1_IDX, member1);
    init_f5(PSETDYNENV_IDX, set_dyn_env);
    init_f5(PADDDYNENV_IDX, add_dyn_env);
    init_f5(PSET_DYNAMIC_IDX, set_dynamic);
    init_f5(PCALL_SUBR_IDX, call_subr);
    init_f5(PAPPLY_IDX, apply);
    init_f5(LIST3_IDX, list3);

    /* string output type */
    init_f6(GETNAME_IDX, get_name);

    /* float output type */
    init_f7(GETFLT_IDX, get_flt);

    /* float input type */
    init_f8(MAKEDOUBLEFLT_IDX, make_double_flt);

    init_deftfunc((tfunc) def_compiled);
    init_tfunctions();
    init_declare();

    return;
}


/* -----for FAST compiler------
 * compiler access cell data by dynamic linked function
 * following are dynamic linked from compiled function.
 */
int get_aux(int x)
{
    return (GET_AUX(x));
}


int set_car(int x, int y)
{
    SET_CAR(x, y);
    return (y);
}

int set_cdr(int x, int y)
{
    SET_CDR(x, y);
    return (y);
}

int set_aux(int x, int y)
{
    SET_AUX(x, y);
    return (y);
}

int set_opt(int x, int y)
{
    SET_OPT(x, y);
    return (x);
}

int set_prop(int x, int y)
{
    SET_PROP(x, y);
    return (y);
}

int set_dynpt(int x)
{
    dp[0] = x;
    return (x);
}


int get_opt(int x)
{
    return (GET_OPT(x));
}


int get_prop(int x)
{
    return (GET_PROP(x));
}

int get_dynpt(void)
{
    return (dp[0]);
}

/* compiled catch & block restore the shelter, since longjmp skips pop */
int get_shelter_pt(int th)
{
    return (lp[th]);
}

int set_shelter_pt(int x, int th)
{
    lp[th] = x;
    return (x);
}

/* unwind-protect of compiled code.
 * Each running unwind-protect has its jmp_buf in cunwind_buf. A nonlocal exit
 * (throw, return-from, error) goes to the newest unwind-protect at first.
 * After its clean-up it goes to the next one, and goes to the target at last.
 */
static _Thread_local jmp_buf **cunwind_buf = NULL;
static _Thread_local int cunwind_size = 0;
static _Thread_local int cunwind_pt = 0;
static _Thread_local struct cunwind_jump pending;

int get_cunwind_pt(void)
{
    return (cunwind_pt);
}

int set_cunwind_pt(int x)
{
    cunwind_pt = x;
    return (x);
}

int cunwind_push(char *buf)
{
    if (cunwind_pt >= cunwind_size) {
	int size = (cunwind_size == 0) ? 256 : cunwind_size * 2;
	jmp_buf **p = realloc(cunwind_buf, sizeof(jmp_buf *) * size);

	if (p == NULL)
	    error(MALLOC_OVERF, "unwind-protect", NIL, 0);
	cunwind_buf = p;
	cunwind_size = size;
    }
    cunwind_buf[cunwind_pt++] = (jmp_buf *) buf;
    return (T);
}

/* go to the next unwind-protect or to the target */
int cunwind_go(char *jump)
{
    memmove(&pending, jump, sizeof(pending));
    catch_arg = pending.catch_arg;
    block_arg = pending.block_arg;
    if (cunwind_pt > pending.limit) {
	cunwind_pt--;
	longjmp(*cunwind_buf[cunwind_pt], 1);
    }
    cunwind_pt = pending.limit;
    longjmp(pending.target, 1);
    return (NIL);
}

int cunwind_start(char *jump)
{
    struct cunwind_jump *p = (struct cunwind_jump *) jump;

    p->catch_arg = catch_arg;
    p->block_arg = block_arg;
    return (cunwind_go(jump));
}

int cunwind_pending(char *jump)
{
    memcpy(jump, &pending, sizeof(pending));
    return (T);
}

/* longjmp for interpreter */
void cunwind_longjmp(jmp_buf target, int limit)
{
    struct cunwind_jump jump;

    if (cunwind_pt <= limit) {
	cunwind_pt = limit;
	longjmp(target, 1);
    }
    jump.limit = limit;
    memcpy(&jump.target, target, sizeof(jmp_buf));
    cunwind_start((char *) &jump);
}

/* ignore-errors of interpreter and compiled code.
 * Running ones are linked from ignore_top. An error goes to the newest one,
 * after the clean-ups inside it (ignore_jump). A nonlocal exit through it
 * passes its unwind buffer and unlinks it, like unwind-protect.
 * The caller does setjmp(p->unwind) and setjmp(p->buf) after ignore_push().
 */
static _Thread_local struct ignore_frame *ignore_top = NULL;

int ignore_push(char *x)
{
    struct ignore_frame *p = (struct ignore_frame *) x;
    const int th = p->th;
    const int state[IGNORE_SAVE] =
	{ ep[th], sp[th], ap[th], lp[th], dp[th], block_pt, catch_pt, cp,
	unwind_pt, unwind_nest, error_handler, input_stream, output_stream
    };

    memcpy(p->save, state, sizeof(state));
    p->prev = ignore_top;
    p->limit = cunwind_pt;
    cunwind_push((char *) &p->unwind);
    ignore_top = p;
    return (T);
}

int ignore_pop(char *x)
{
    struct ignore_frame *p = (struct ignore_frame *) x;

    ignore_top = p->prev;
    cunwind_pt = p->limit;
    return (T);
}

/* after an error, restore the state at the start */
int ignore_restore(char *x)
{
    struct ignore_frame *p = (struct ignore_frame *) x;
    const int th = p->th;

    ep[th] = p->save[0];
    sp[th] = p->save[1];
    ap[th] = p->save[2];
    lp[th] = p->save[3];
    dp[th] = p->save[4];
    block_pt = p->save[5];
    catch_pt = p->save[6];
    cp = p->save[7];
    unwind_pt = p->save[8];
    unwind_nest = p->save[9];
    error_handler = p->save[10];
    input_stream = p->save[11];
    output_stream = p->save[12];
    error_flag = false;
    return (T);
}

void ignore_reset(void)
{
    ignore_top = NULL;
}

/* when an error occurs, go to the newest ignore-errors if it exists */
void ignore_jump(void)
{
    struct ignore_frame *p = ignore_top;

    /* A handler installed inside ignore-errors gets the condition first. */
    if (p == NULL || error_handler != p->save[10])
	return;
    handling_resource_err = false;
    /* clean-ups of interpreter's unwind-protect */
    while (unwind_pt > p->save[8]) {
	unwind_pt--;
	apply(unwind_buf[unwind_pt], NIL, p->th);
    }
    /* clean-ups of compiled unwind-protect, and then p->buf */
    cunwind_longjmp(p->buf, p->limit + 1);
}


int call_subr(int func, int arglist, int th)
{
    if (IS_COMPILED(func) && GET_CDR(func) != NIL)
	arglist = cons(GET_CDR(func), arglist);
    return ((GET_SUBR(func)) (arglist, th));
}

int make_int_long(int n)
{
    int addr;

    addr = freshcell();
    SET_TAG(addr, LONGN);
    SET_LONG(addr, (long long int) n);
    SET_AUX(addr, cinteger);	/* class integer */
    return (addr);
}

int make_str_flt(const char *str)
{
    return (make_flt(atof(str)));
}

int make_double_flt(double x)
{
    return (make_flt(x));
}

int make_str_long(const char *str)
{
    return (make_long(atol(str)));
}

static inline int HexDigitToNybble(char c)
{
    if (!isdigit(c)) {
	static const int codesToSkip = 'A' - '9' - 1;
	c -= codesToSkip;
    }
    return c - '0';
}

int make_fast_str_long(const char *str)
{
    uint64_t u = 0;
    for (int i = 0; i < 8; i++) {
	uint8_t hi_nybble = HexDigitToNybble(str[14 - (i << 1)]);
	uint8_t lo_nybble = HexDigitToNybble(str[15 - (i << 1)]);
	uint64_t byte = (hi_nybble << 4) | lo_nybble;
	u |= (byte << (i << 3));
    }
    return make_long(u);
}

int nth_cdr(int n, int x)
{
    if (n == 0)
	return (x);
    else
	return (nth_cdr(n - 1, cdr(x)));
}



int a_adaptp(int x, int y)
{

    if (!CELLRANGE(x)) {
	/* fixnum is immediate. so fixnum data is out of cellrange */
	if (cfixnum == GET_AUX(y))	/* cfixnum is <class fixnum> */
	    return (1);
	else if (subclassp(cfixnum, GET_AUX(y)))
	    return (1);
	else
	    return (0);
    }
    if (x >= cell_size) {
	error(ILLEGAL_ARGS, "a_adaptp", x, 0);
	return (0);
    } else if (GET_AUX(x) == GET_AUX(y))
	return (1);
    else if (subclassp(GET_AUX(x), GET_AUX(y)))
	return (1);
    else
	return (0);
}


int a_matchp(int x, int y)
{

    if (!CELLRANGE(x)) {
	/* when x is out of cell range, x is fixnum */
	if (cfixnum == GET_AUX(y))
	    return (1);
	else if (subclassp(cfixnum, GET_AUX(y)))
	    /* subclass is also eqclass. */
	    return (1);
	else
	    return (0);
    }
    if (x >= cell_size) {
	error(ILLEGAL_ARGS, "a-matchp", x, 0);
	return (0);
    } else if (GET_AUX(x) == GET_AUX(y))
	return (1);
    else if (subclassp(GET_AUX(x), GET_AUX(y)))
	return (1);
    else
	return (0);
}



int fast_length(int x)
{
    int res;

    if (!listp(x) && !vectorp(x) && !stringp(x)) {
	error(ILLEGAL_ARGS, "length", x, 0);
    }

    if (listp(x))
	res = length(x);
    else if (vectorp(x))
	res = vector_length(x);
    else
	res = string_length(x);

    return (INT_FLAG | res);
}


int fast_car(int x)
{
    if (!(IS_LIST(x)))
	error(NOT_LIST, "car", x, 0);
    if (IS_NIL(x))
	error(NOT_LIST, "car", x, 0);

    return (GET_CAR(x));
}


int fast_cdr(int x)
{
    if (!(IS_LIST(x)))
	error(NOT_LIST, "cdr", x, 0);
    if (IS_NIL(x))
	error(NOT_LIST, "cdr", x, 0);

    return (GET_CDR(x));
}


int set_dynamic(int x, int y, int th)
{
    if (find_dyn(x, 0) != FAILSE)
	set_dyn_env(x, y, th);
    else
	error(UNDEF_VAR, "set-dynamic", x, th);

    return (y);
}

int set_catch_symbols(int x)
{
    //catch_symbols = x;
    return (x);
}


char *get_name(int x)
{
    return (GET_NAME(x));
}

double get_flt(int x)
{
    return (GET_FLT(x));
}

int jump_to_repl()
{
    longjmp(repl_buf, 1);
    return (0);
}
