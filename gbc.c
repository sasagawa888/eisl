/*
 * garbage collenction
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include "eisl.h"

#define DBG_PRINTF(msg,arg)     if(gbc_flag) printf(msg,arg)

/* mark&sweep garbage collection */
DEF_PREDICATE(EMPTY, EMP)
int gbc(void)
{
    if (worker_id)
	pause_for_gc();
    else
	gbc_sequence();
    return 0;
}


static inline void MARK_CELL(int addr)
{
    heap[addr].flag = USE;
}

static inline bool USED_CELL(int addr)
{
    return (heap[addr].flag == USE);
}


static inline void NOMARK_CELL(int addr)
{
    heap[addr].flag = FRE;
}


/* explicit stack for marking, recursion crashes on long lists */
static int *mark_stack = NULL;
static int mark_size = 0;
static int mark_pt = 0;

static void mark_push(int addr)
{
    if (addr < 0 || addr >= cell_size || USED_CELL(addr))
	return;

    MARK_CELL(addr);		/* each cell is pushed only once */
    if (mark_pt >= mark_size) {
	int new_size = (mark_size == 0) ? 65536 : mark_size * 2;
	int *new_stack = realloc(mark_stack, sizeof(int) * new_size);

	if (new_stack == NULL) {
	    fprintf(stderr, "Cannot allocate stack for GC\n");
	    exit(EXIT_FAILURE);
	}
	mark_stack = new_stack;
	mark_size = new_size;
    }
    mark_stack[mark_pt++] = addr;
}

static void mark_children(int addr);

/* Compiled code holds cells only in C variables. e.g. variables of let.
 * So every int in the C stack of this thread which looks like a cell
 * address is regarded as living (conservative).
 * Cells are never moved by GC, therefore a wrong guess only keeps garbage.
 */
_Thread_local char *stack_base = NULL;	/* bottom of C stack, set by main() and parallel() */

__attribute__((noinline))
void mark_c_stack(char *p, char *base)
{
    int addr;

    if (base == NULL)
	return;
    for (; p + sizeof(int) <= base; p += sizeof(int)) {
	addr = *(volatile int *) p;
	if (addr > 0 && addr < cell_size)
	    mark_cell(addr);
    }
}

/* Start in a child frame to include registers spilled by the caller. */
__attribute__((noinline))
static void mark_main_stack(void)
{
    mark_c_stack(__builtin_frame_address(0), stack_base);
}

/* living bignums. collected while marking */
static int *big_list = NULL;
static int big_list_size = 0;
static int big_list_pt = 0;

static void big_list_push(int addr)
{
    if (big_list_pt >= big_list_size) {
	int new_size = (big_list_size == 0) ? 4096 : big_list_size * 2;
	int *new_list = realloc(big_list, sizeof(int) * new_size);

	if (new_list == NULL) {
	    fprintf(stderr, "Cannot allocate bignum list for GC\n");
	    exit(EXIT_FAILURE);
	}
	big_list = new_list;
	big_list_size = new_size;
    }
    big_list[big_list_pt++] = addr;
}


void gbc_sequence(void)
{
    int addr, i, j;

    DBG_PRINTF("enter  M&S-GC free=%d\n", fc[0]);

    big_list_pt = 0;
    /* mark hash table */
    for (i = 0; i < HASHTBSIZE; i++)
	mark_cell(cell_hash_table[i]);

    /* mark C stack. registers are saved in this frame before it */
    __builtin_unwind_init();
    mark_main_stack();
    mark_worker_stacks();

    /* mark nil and t */
    MARK_CELL(NIL);
    MARK_CELL(T);

    /* mark local environment */
    for (j = 0; j <= mt_queue_num; j++)
	mark_cell(ep[j]);
    /* mark stack */
    for (j = 0; j <= mt_queue_num; j++) {
	for (i = 0; i < sp[j]; i++)
	    mark_cell(stack[i][j]);
    }
    /* mark cell binded by argstack */
    for (j = 0; j <= mt_queue_num; j++) {
	for (i = 0; i < ap[j]; i++)
	    mark_cell(argstk[i][j]);
    }
    /* mark tagbody symbol */
    mark_cell(tagbody_tag);
    /* mark thunk for unwind-protect */
    for (i = 0; i < unwind_pt; i++)
	mark_cell(unwind_buf[i]);
    /* mark error_handler */
    mark_cell(error_handler);
    /* mark stream */
    mark_cell(standard_input);
    mark_cell(standard_output);
    mark_cell(standard_error);
    mark_cell(input_stream);
    mark_cell(output_stream);
    mark_cell(error_stream);
    /* mark shelter */
    for (j = 0; j <= mt_queue_num; j++) {
	for (i = 0; i < lp[j]; i++)
	    mark_cell(shelter[i][j]);
    }
    /* mark dynamic environment */
    for (j = 0; j <= mt_queue_num; j++) {
	for (i = 0; i < dp[j]; i++)
	    mark_cell(dynamic[i][1][j]);
    }
    /* mark generic_list */
    mark_cell(generic_list);
    mark_cell(generic_vars);
    mark_cell(next_method);

    /* mark setf_list. generic functions related setf */
    mark_cell(setf_list);

    /* all living bignums are found */
    big_compact(big_list, big_list_pt);

    if (!thread_flag) {
	addr = 0;
	hp[0] = NIL;
	fc[0] = 0;
	while (addr < cell_size) {
	    if (USED_CELL(addr))
		NOMARK_CELL(addr);
	    else {
		clr_cell(addr);
		SET_CDR(addr, hp[0]);
		hp[0] = addr;
		fc[0]++;
	    }
	    addr++;
	}
    } else {
	for (i = 0; i <= mt_queue_num; i++) {
	    hp[i] = NIL;
	    fc[i] = 0;
	}
	addr = 0;
	i = 0;
	while (addr < cell_size) {
	    if (USED_CELL(addr)) {
		NOMARK_CELL(addr);
	    } else {
		clr_cell(addr);
		SET_CDR(addr, hp[i]);
		hp[i] = addr;
		fc[i]++;
		i++;
		if (i > mt_queue_num)
		    i = 0;

	    }
	    addr++;
	}

    }

    DBG_PRINTF("exit   M&S-GC free=%d\n", fc[0]);

}


void mark_cell(int addr)
{
    mark_push(addr);
    while (mark_pt > 0)
	mark_children(mark_stack[--mark_pt]);
}

static void mark_children(int addr)
{
    int i, m, n, x;

    switch (GET_TAG(addr)) {
    case EMP:
    case INTN:
    case FLTN:
    case LONGN:
    case CHR:
    case STR:
    case STREAM:
	return;
    case BIGN:
	big_list_push(addr);
	return;
    case VEC:
	n = vector_length(addr);
	for (i = 0; i < n; i++) {
	    x = GET_VEC_ELT(addr, i);
	    mark_push(x);
	}
	return;

    case ARR:
	m = array_length(addr);
	n = 1;
	while (!nullp(m)) {
	    n = n * GET_INT(car(m));
	    m = cdr(m);
	}
	for (i = 0; i < n; i++) {
	    x = GET_VEC_ELT(addr, i);
	    mark_push(x);
	}
	mark_push(cdr(addr));	/* dimension */
	return;

    case SYM:
	mark_push(car(addr));
	mark_push(cdr(addr));
	mark_push(GET_AUX(addr));
	mark_push(GET_PROP(addr));
	return;
    case FUNC:
	mark_push(car(addr));
	mark_push(cdr(addr));
	mark_push(GET_AUX(addr));
	mark_push(GET_PROP(addr));
	return;
    case MACRO:
    case GENERIC:
    case METHOD:
    case CLASS:
    case LIS:
	mark_push(car(addr));
	mark_push(cdr(addr));
	mark_push(GET_AUX(addr));
	return;
    case INSTANCE:
	mark_push(car(addr));
	mark_push(cdr(addr));
	mark_push(GET_AUX(addr));
	mark_push(GET_OPT(addr));
	return;
    case COMPILED:
    case SUBR:
	mark_push(GET_AUX(addr));
	mark_push(GET_CDR(addr));	//compiled lambda's free variables
	return;
    case FSUBR:
	mark_push(GET_AUX(addr));
	return;
    default:
	return;
    }
}


void clr_cell(int addr)
{
    if (IS_VECTOR(addr) || IS_ARRAY(addr)) {
	if (heap[addr].val.car.dyna_vec != NULL)
	    free(heap[addr].val.car.dyna_vec);
	heap[addr].val.car.dyna_vec = NULL;
    }

    SET_TAG(addr, EMP);
    if (heap[addr].name != NULL) {
	free(heap[addr].name);
	heap[addr].name = NULL;
    }
    SET_CAR(addr, 0);
    SET_CDR(addr, 0);
    SET_AUX(addr, 0);
    SET_PROP(addr, 0);
    SET_OPT(addr, 0);
    SET_TR(addr, 0);
}

/* when free cells are less FREESIZE, invoke gbc() */
int check_gbc(int th)
{
    if (ctrl_c_flag) {
	if (parallel_flag) {
	    ctrl_c_flag = 0;
	    printf("ctrl+C\n");
	    fflush(stdout);
	    longjmp(thread_buf, 1);
	} else {
	    ctrl_c_flag = 0;
	    printf("ctrl+C\n");
	    fflush(stdout);
	    longjmp(repl_buf, 1);
	}
    }


    if (worker_id)
	poll_gc();
    int limit = FREESIZE;
    if (thread_flag && limit > cell_size / (2 * (mt_queue_num + 1)))
	limit = cell_size / (2 * (mt_queue_num + 1));
    if (fc[th] < limit || big_pt0 >= big_gc_limit) {
	gbc();
    }


    return 0;
}


int freecell(void)
{
    return (fc[0]);
}
