/* m68k bbb: opt_elim_dead_assign2 (e0) removed "moveq #32,d2" in front of
   "or.b #1,d2" as a superfluous clear, because the upper 24 bits of d2 were
   known to be zero.  The or.b reads the low byte, so the flags became 1
   instead of 33.  Shape of sqlite3CompleteInsertion
   (pik_flags = update_flags ? update_flags : OPFLAG_LASTROWID; ... |= 1)
   after bb-reorder copied the join block into the cold path.  */

extern void abort (void);

struct V { short p5; };

int sink_n;

__attribute__((noinline, noclone)) void
g (int n, int m)
{
  sink_n += n + m;
}

__attribute__((noinline, noclone)) int
k (int n)
{
  return n * 3;
}

__attribute__((noinline, noclone)) void
f (struct V *v, int upd, int append, int seek, int n)
{
  unsigned char fl;
  if (n > 5)
    fl = k (n);
  else
    {
      fl = upd;
      if (__builtin_expect (upd == 0, 0))
	fl = 32;
      fl |= 1;
    }
  if (append)
    fl |= 8;
  if (seek)
    fl |= 16;
  g (n, 1);
  v->p5 = fl;
}

int
main (void)
{
  struct V v;
  f (&v, 0, 0, 0, 1);
  if (v.p5 != 33)
    abort ();
  f (&v, 4, 1, 1, 1);
  if (v.p5 != 29)
    abort ();
  f (&v, 0, 1, 0, 1);
  if (v.p5 != 41)
    abort ();
  return 0;
}
