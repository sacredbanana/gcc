/* m68k bbb: opt_propagate_moves moved the first copy of a DImode loop
   variable in front of the loop and the copy-back behind it, although the
   loop's own back-edge jump (on m68k the DImode compare is inside the jump
   insn) still read the original register pair.  The loop then tested
   registers nobody updated and never ended.  Reduced with creduce from
   sqlite3WhereBegin (Bitmask b = colUsed; for (; b; b >>= 1, n++);).  */

typedef struct c c;
struct c { long l; };
struct d { int m; c a[4]; };
struct o { char p; };

extern void abort (void);
extern void h (int *);

struct o *n;
struct d *q;
int q_0, s, sink_n;
int *t_w;

__attribute__((noinline, noclone)) void
h (int *p)
{
  sink_n += *p;
}

__attribute__((noinline, noclone)) void
t (void)
{
  int x;
  int *v = t_w;
  struct o *y;
  int aa;

  x = q_0;
  for (aa = 0, y = n; aa < x; aa++, y++)
    {
      c ab = q->a[y->p];
      if (aa == 0)
        {
          unsigned long long b = ab.l;
          for (; b; b = b >> 1, s++)
            ;
          h (v - 1);
        }
      h (v);
    }
}

int
main (void)
{
  static struct o objs[2] = { { 3 }, { 1 } };
  static struct d dd = { 2, { { 0 }, { 5 }, { 6 }, { 0x7fffffffL } } };
  static int arr[2] = { 1, 2 };

  n = objs;
  q = &dd;
  q_0 = 2;
  t_w = arr + 1;
  t ();
  /* 0x7fffffff has 31 significant bits.  */
  if (s != 31)
    abort ();
  /* h (v - 1) once, h (v) twice.  */
  if (sink_n != 1 + 2 + 2)
    abort ();
  return 0;
}
