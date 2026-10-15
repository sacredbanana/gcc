/* m68k-costs.cc - unified m68k RTX cost model.

   One engine, one pair of tables (speed, size) per CPU.
   The active pair is chosen once from TUNE_68000_10 / m68k_tune.

   Overrides are loaded from the file named by M68K_COSTS_FILE, into
   the active CPU's active table only. No fallback filenames.

   Adding a new CPU means adding one speed table and one size table,
   plus a case in m68k_cost_select(). The engine does not change. */

#define IN_TARGET_CODE 1

#include "config.h"
#include "system.h"
#include "coretypes.h"
#include "backend.h"
#include "cfghooks.h"
#include "tree.h"
#include "rtl.h"

#define USE_MOVQ(i)	((unsigned) ((i) + 128) <= 255)

/* ============================================
   Cost index enum - order must match cost_map[]
   ============================================ */
enum m68k_cost_idx {
    IDX_REG,
    IDX_MEM_PLUS_REG_DISP,
    IDX_MEM_PLUS_REG_REG,
    IDX_MEM_OTHER,
    IDX_CONST_INT_Q,
    IDX_CONST_INT_W,
    IDX_CONST_INT_L,
    IDX_CONST_DOUBLE,
    IDX_SYMBOL,
    IDX_PLUS_REG_REG,
    IDX_PLUS_REG_CONSTQ,
    IDX_PLUS_REG_CONSTW,
    IDX_PLUS_REG_CONSTL,
    IDX_PLUS_OTHER,
    IDX_LOGIC_REG_CONST,
    IDX_SHIFT_CONST,
    IDX_SHIFT_CONST_W,
    IDX_BRANCH,
    IDX_SET_REG_REG,
    IDX_CALL_OTHER,
    IDX_MULU_L,
    IDX_MULU_W,
    IDX_DIV_L,
    IDX_DIV_W,
    IDX_ADD_L,
    IDX_SUB_L,
    IDX_MOVE_L,
    IDX_MOVEQ,
    IDX_LSL_SHIFT,
    IDX_COUNT
};

/* Globale Tabellenpuffer */
static int cost_speed_68000_10[IDX_COUNT];
static int cost_size_68000_10[IDX_COUNT];

static int cost_speed_68020[IDX_COUNT];
static int cost_size_68020[IDX_COUNT];

static int cost_speed_68030[IDX_COUNT];
static int cost_size_68030[IDX_COUNT];

static int cost_speed_68040[IDX_COUNT];
static int cost_size_68040[IDX_COUNT];

static int cost_speed_68080[IDX_COUNT];
static int cost_size_68080[IDX_COUNT];

/* ============================================
   Hilfsfunktion für ISO-C++ kompatible Zuweisung
   ============================================ */
static inline void
set_cost (int t[IDX_COUNT], enum m68k_cost_idx idx, int val)
{
    t[idx] = val;
}

/* ============================================
   68000/010 - SPEED / SIZE
   ============================================ */
static void
init_cost_speed_68000_10 (int t[IDX_COUNT])
{
    for (int i = 0; i < IDX_COUNT; ++i) t[i] = 0;

    set_cost (t, IDX_REG,                   13);
    set_cost (t, IDX_MEM_PLUS_REG_DISP,      7);
    set_cost (t, IDX_MEM_PLUS_REG_REG,       6);
    set_cost (t, IDX_CONST_INT_Q,            3);
    set_cost (t, IDX_CONST_INT_W,           11);
    set_cost (t, IDX_CONST_INT_L,            5);
    set_cost (t, IDX_SYMBOL,                18);
    set_cost (t, IDX_PLUS_REG_REG,          10);
    set_cost (t, IDX_PLUS_REG_CONSTQ,        4);
    set_cost (t, IDX_PLUS_OTHER,            21);
    set_cost (t, IDX_LOGIC_REG_CONST,        9);
    set_cost (t, IDX_SHIFT_CONST,            6);
    set_cost (t, IDX_SHIFT_CONST_W,          7);
    set_cost (t, IDX_SET_REG_REG,            3);
    set_cost (t, IDX_CALL_OTHER,            16);
    set_cost (t, IDX_MULU_L,               180);
    set_cost (t, IDX_DIV_L,                180);
    set_cost (t, IDX_DIV_W,                 27);
    set_cost (t, IDX_LSL_SHIFT,             12);
}

static void
init_cost_size_68000_10 (int t[IDX_COUNT])
{
    for (int i = 0; i < IDX_COUNT; ++i) t[i] = 0;

    set_cost (t, IDX_REG,                    5);
    set_cost (t, IDX_MEM_PLUS_REG_DISP,      1);
    set_cost (t, IDX_MEM_OTHER,              1);
    set_cost (t, IDX_CONST_INT_Q,           20);
    set_cost (t, IDX_CONST_INT_W,            1);
    set_cost (t, IDX_CONST_DOUBLE,           9);
    set_cost (t, IDX_SYMBOL,                12);
    set_cost (t, IDX_PLUS_REG_REG,           5);
    set_cost (t, IDX_PLUS_REG_CONSTQ,       20);
    set_cost (t, IDX_PLUS_REG_CONSTL,        1);
    set_cost (t, IDX_PLUS_OTHER,            12);
    set_cost (t, IDX_LOGIC_REG_CONST,        8);
    set_cost (t, IDX_SHIFT_CONST,            2);
    set_cost (t, IDX_SET_REG_REG,            1);
    set_cost (t, IDX_CALL_OTHER,            11);
    set_cost (t, IDX_MULU_L,               180);
    set_cost (t, IDX_DIV_L,                180);
    set_cost (t, IDX_DIV_W,                 27);
    set_cost (t, IDX_LSL_SHIFT,              8);
}

/* ============================================
   68020 - SPEED / SIZE
   ============================================ */
static void
init_cost_speed_68020 (int t[IDX_COUNT])
{
    for (int i = 0; i < IDX_COUNT; ++i) t[i] = 0;

    set_cost (t, IDX_REG,                   20);
    set_cost (t, IDX_MEM_PLUS_REG_DISP,     11);
    set_cost (t, IDX_MEM_PLUS_REG_REG,       4);
    set_cost (t, IDX_MEM_OTHER,              3);
    set_cost (t, IDX_CONST_INT_W,           15);
    set_cost (t, IDX_CONST_INT_L,           16);
    set_cost (t, IDX_SYMBOL,                 7);
    set_cost (t, IDX_PLUS_REG_REG,           5);
    set_cost (t, IDX_PLUS_REG_CONSTQ,        1);
    set_cost (t, IDX_PLUS_REG_CONSTL,        5);
    set_cost (t, IDX_PLUS_OTHER,            14);
    set_cost (t, IDX_LOGIC_REG_CONST,        7);
    set_cost (t, IDX_SHIFT_CONST,            4);
    set_cost (t, IDX_SET_REG_REG,            1);
    set_cost (t, IDX_CALL_OTHER,             8);
    set_cost (t, IDX_MULU_L,                43);
    set_cost (t, IDX_MULU_W,                27);
    set_cost (t, IDX_DIV_L,                 43);
    set_cost (t, IDX_DIV_W,                 27);
    set_cost (t, IDX_LSL_SHIFT,              4);
}

static void
init_cost_size_68020 (int t[IDX_COUNT])
{
    for (int i = 0; i < IDX_COUNT; ++i) t[i] = 0;

    set_cost (t, IDX_REG,                    5);
    set_cost (t, IDX_MEM_PLUS_REG_DISP,      1);
    set_cost (t, IDX_MEM_OTHER,              1);
    set_cost (t, IDX_CONST_INT_Q,           20);
    set_cost (t, IDX_CONST_INT_W,            1);
    set_cost (t, IDX_CONST_DOUBLE,           9);
    set_cost (t, IDX_SYMBOL,                12);
    set_cost (t, IDX_PLUS_REG_REG,           5);
    set_cost (t, IDX_PLUS_REG_CONSTQ,       20);
    set_cost (t, IDX_PLUS_REG_CONSTL,        1);
    set_cost (t, IDX_PLUS_OTHER,            12);
    set_cost (t, IDX_LOGIC_REG_CONST,        8);
    set_cost (t, IDX_SHIFT_CONST,            2);
    set_cost (t, IDX_SET_REG_REG,            1);
    set_cost (t, IDX_CALL_OTHER,            11);
    set_cost (t, IDX_MULU_L,                43);
    set_cost (t, IDX_MULU_W,                27);
    set_cost (t, IDX_DIV_L,                 43);
    set_cost (t, IDX_DIV_W,                 27);
    set_cost (t, IDX_ADD_L,                  2);
    set_cost (t, IDX_SUB_L,                  2);
    set_cost (t, IDX_MOVE_L,                 2);
    set_cost (t, IDX_MOVEQ,                  2);
    set_cost (t, IDX_LSL_SHIFT,              2);
}

/* ============================================
   68030 - SPEED / SIZE
   ============================================ */
static void
init_cost_speed_68030 (int t[IDX_COUNT])
{
    for (int i = 0; i < IDX_COUNT; ++i) t[i] = 0;

    set_cost (t, IDX_REG,                   20);
    set_cost (t, IDX_MEM_PLUS_REG_DISP,     11);
    set_cost (t, IDX_MEM_PLUS_REG_REG,       4);
    set_cost (t, IDX_MEM_OTHER,              3);
    set_cost (t, IDX_CONST_INT_W,           15);
    set_cost (t, IDX_CONST_INT_L,           16);
    set_cost (t, IDX_SYMBOL,                 7);
    set_cost (t, IDX_PLUS_REG_REG,           5);
    set_cost (t, IDX_PLUS_REG_CONSTQ,        1);
    set_cost (t, IDX_PLUS_REG_CONSTL,        5);
    set_cost (t, IDX_PLUS_OTHER,            14);
    set_cost (t, IDX_LOGIC_REG_CONST,        7);
    set_cost (t, IDX_SHIFT_CONST,            4);
    set_cost (t, IDX_SET_REG_REG,            1);
    set_cost (t, IDX_CALL_OTHER,             8);
    set_cost (t, IDX_MULU_L,                43);
    set_cost (t, IDX_MULU_W,                27);
    set_cost (t, IDX_DIV_L,                 44);
    set_cost (t, IDX_DIV_W,                 27);
    set_cost (t, IDX_LSL_SHIFT,              4);
}

static void
init_cost_size_68030 (int t[IDX_COUNT])
{
    for (int i = 0; i < IDX_COUNT; ++i) t[i] = 0;

    set_cost (t, IDX_REG,                    5);
    set_cost (t, IDX_MEM_PLUS_REG_DISP,      1);
    set_cost (t, IDX_MEM_OTHER,              1);
    set_cost (t, IDX_CONST_INT_Q,           20);
    set_cost (t, IDX_CONST_INT_W,            1);
    set_cost (t, IDX_CONST_DOUBLE,           9);
    set_cost (t, IDX_SYMBOL,                12);
    set_cost (t, IDX_PLUS_REG_REG,           5);
    set_cost (t, IDX_PLUS_REG_CONSTQ,       20);
    set_cost (t, IDX_PLUS_REG_CONSTL,        1);
    set_cost (t, IDX_PLUS_OTHER,            12);
    set_cost (t, IDX_LOGIC_REG_CONST,        8);
    set_cost (t, IDX_SHIFT_CONST,            2);
    set_cost (t, IDX_SET_REG_REG,            1);
    set_cost (t, IDX_CALL_OTHER,            11);
    set_cost (t, IDX_MULU_L,                44);
    set_cost (t, IDX_MULU_W,                27);
    set_cost (t, IDX_DIV_L,                 44);
    set_cost (t, IDX_DIV_W,                 27);
    set_cost (t, IDX_ADD_L,                  2);
    set_cost (t, IDX_SUB_L,                  2);
    set_cost (t, IDX_MOVE_L,                 2);
    set_cost (t, IDX_MOVEQ,                  2);
    set_cost (t, IDX_LSL_SHIFT,              4);
}

/* ============================================
   68040 - SPEED / SIZE
   ============================================ */
static void
init_cost_speed_68040 (int t[IDX_COUNT])
{
    for (int i = 0; i < IDX_COUNT; ++i) t[i] = 0;

    set_cost (t, IDX_REG,                   20);
    set_cost (t, IDX_MEM_PLUS_REG_DISP,      1);
    set_cost (t, IDX_MEM_PLUS_REG_REG,       5);
    set_cost (t, IDX_MEM_OTHER,              3);
    set_cost (t, IDX_CONST_INT_Q,            4);
    set_cost (t, IDX_CONST_INT_W,           19);
    set_cost (t, IDX_CONST_INT_L,            4);
    set_cost (t, IDX_CONST_DOUBLE,           4);
    set_cost (t, IDX_SYMBOL,                26);
    set_cost (t, IDX_PLUS_REG_REG,          13);
    set_cost (t, IDX_PLUS_REG_CONSTQ,        1);
    set_cost (t, IDX_PLUS_REG_CONSTW,        2);
    set_cost (t, IDX_PLUS_REG_CONSTL,       15);
    set_cost (t, IDX_PLUS_OTHER,             8);
    set_cost (t, IDX_LOGIC_REG_CONST,       11);
    set_cost (t, IDX_SHIFT_CONST,            8);
    set_cost (t, IDX_SHIFT_CONST_W,          1);
    set_cost (t, IDX_SET_REG_REG,           13);
    set_cost (t, IDX_MULU_L,                20);
    set_cost (t, IDX_MULU_W,                14);
    set_cost (t, IDX_DIV_L,                 38);
    set_cost (t, IDX_DIV_W,                 20);
    set_cost (t, IDX_LSL_SHIFT,             22);
}

static void
init_cost_size_68040 (int t[IDX_COUNT])
{
    for (int i = 0; i < IDX_COUNT; ++i) t[i] = 0;

    set_cost (t, IDX_REG,                    5);
    set_cost (t, IDX_MEM_PLUS_REG_DISP,      1);
    set_cost (t, IDX_MEM_OTHER,              1);
    set_cost (t, IDX_CONST_INT_Q,           20);
    set_cost (t, IDX_CONST_INT_W,            1);
    set_cost (t, IDX_CONST_DOUBLE,           9);
    set_cost (t, IDX_SYMBOL,                12);
    set_cost (t, IDX_PLUS_REG_REG,           5);
    set_cost (t, IDX_PLUS_REG_CONSTQ,       20);
    set_cost (t, IDX_PLUS_REG_CONSTL,        1);
    set_cost (t, IDX_PLUS_OTHER,            12);
    set_cost (t, IDX_LOGIC_REG_CONST,        8);
    set_cost (t, IDX_SHIFT_CONST,            2);
    set_cost (t, IDX_SET_REG_REG,            1);
    set_cost (t, IDX_CALL_OTHER,            11);
    set_cost (t, IDX_MULU_L,                20);
    set_cost (t, IDX_MULU_W,                14);
    set_cost (t, IDX_DIV_L,                 38);
    set_cost (t, IDX_DIV_W,                 20);
    set_cost (t, IDX_ADD_L,                  1);
    set_cost (t, IDX_SUB_L,                  1);
    set_cost (t, IDX_MOVE_L,                 1);
    set_cost (t, IDX_MOVEQ,                  1);
    set_cost (t, IDX_LSL_SHIFT,              2);
}

/* ============================================
   68080 (Apollo) - SPEED / SIZE
   ============================================ */
static void
init_cost_speed_68080 (int t[IDX_COUNT])
{
    for (int i = 0; i < IDX_COUNT; ++i) t[i] = 0;

    set_cost (t, IDX_MEM_PLUS_REG_REG,       3);
    set_cost (t, IDX_MEM_OTHER,              5);
    set_cost (t, IDX_CONST_INT_Q,            8);
    set_cost (t, IDX_CONST_INT_L,            3);
    set_cost (t, IDX_PLUS_REG_REG,          13);
    set_cost (t, IDX_PLUS_REG_CONSTL,        2);
    set_cost (t, IDX_PLUS_OTHER,            23);
    set_cost (t, IDX_SHIFT_CONST,            2);
    set_cost (t, IDX_SHIFT_CONST_W,         10);
    set_cost (t, IDX_BRANCH,                10);
    set_cost (t, IDX_SET_REG_REG,            5);
    set_cost (t, IDX_MULU_L,                 4);
    set_cost (t, IDX_MULU_W,                 3);
    set_cost (t, IDX_DIV_L,                 10);
    set_cost (t, IDX_DIV_W,                  6);
    set_cost (t, IDX_LSL_SHIFT,              1);
}

static void
init_cost_size_68080 (int t[IDX_COUNT])
{
    for (int i = 0; i < IDX_COUNT; ++i) t[i] = 0;

    set_cost (t, IDX_REG,                    5);
    set_cost (t, IDX_MEM_PLUS_REG_DISP,      1);
    set_cost (t, IDX_MEM_OTHER,              1);
    set_cost (t, IDX_CONST_INT_Q,           20);
    set_cost (t, IDX_CONST_INT_W,            1);
    set_cost (t, IDX_CONST_DOUBLE,           9);
    set_cost (t, IDX_SYMBOL,                12);
    set_cost (t, IDX_PLUS_REG_REG,           5);
    set_cost (t, IDX_PLUS_REG_CONSTQ,       20);
    set_cost (t, IDX_PLUS_REG_CONSTL,        1);
    set_cost (t, IDX_PLUS_OTHER,            12);
    set_cost (t, IDX_LOGIC_REG_CONST,        8);
    set_cost (t, IDX_SHIFT_CONST,            2);
    set_cost (t, IDX_SET_REG_REG,            1);
    set_cost (t, IDX_CALL_OTHER,            11);
    set_cost (t, IDX_MULU_L,                 4);
    set_cost (t, IDX_MULU_W,                 3);
    set_cost (t, IDX_DIV_L,                 10);
    set_cost (t, IDX_DIV_W,                  6);
    set_cost (t, IDX_LSL_SHIFT,              1);
}

/* ============================================
   Cost file (name -> index in the active table)
   ============================================ */

struct cost_map_entry {
    const char *name;
    int         index;
};

static const struct cost_map_entry cost_map[] = {
    { "cost_reg",               IDX_REG },
    { "cost_mem_plus_reg_disp", IDX_MEM_PLUS_REG_DISP },
    { "cost_mem_plus_reg_reg",  IDX_MEM_PLUS_REG_REG },
    { "cost_mem_other",         IDX_MEM_OTHER },
    { "cost_const_int_q",       IDX_CONST_INT_Q },
    { "cost_const_int_w",       IDX_CONST_INT_W },
    { "cost_const_int_l",       IDX_CONST_INT_L },
    { "cost_const_double",      IDX_CONST_DOUBLE },
    { "cost_symbol",            IDX_SYMBOL },
    { "cost_plus_reg_reg",      IDX_PLUS_REG_REG },
    { "cost_plus_reg_constq",   IDX_PLUS_REG_CONSTQ },
    { "cost_plus_reg_constw",   IDX_PLUS_REG_CONSTW },
    { "cost_plus_reg_constl",   IDX_PLUS_REG_CONSTL },
    { "cost_plus_other",        IDX_PLUS_OTHER },
    { "cost_logic_reg_const",   IDX_LOGIC_REG_CONST },
    { "cost_shift_const",       IDX_SHIFT_CONST },
    { "cost_shift_const_w",     IDX_SHIFT_CONST_W },
    { "cost_branch",            IDX_BRANCH },
    { "cost_set_reg_reg",       IDX_SET_REG_REG },
    { "cost_call_other",        IDX_CALL_OTHER },
    { "cost_mulu_l",            IDX_MULU_L },
    { "cost_mulu_w",            IDX_MULU_W },
    { "cost_div_l",             IDX_DIV_L },
    { "cost_div_w",             IDX_DIV_W },
    { "cost_add_l",             IDX_ADD_L },
    { "cost_sub_l",             IDX_SUB_L },
    { "cost_move_l",            IDX_MOVE_L },
    { "cost_moveq",             IDX_MOVEQ },
    { "cost_lsl_shift",         IDX_LSL_SHIFT },
};

/* ============================================
   Active table selection & initialization
   ============================================ */

static int *active_speed;
static int *active_size;

static void
m68k_select_cost_tables (void)
{
    if (TUNE_68000_10)
      {
        init_cost_speed_68000_10 (cost_speed_68000_10);
        init_cost_size_68000_10  (cost_size_68000_10);
        active_speed = cost_speed_68000_10;
        active_size  = cost_size_68000_10;
      }
    else if (m68k_tune == u68020 || m68k_tune == u68020_40)
      {
        init_cost_speed_68020 (cost_speed_68020);
        init_cost_size_68020  (cost_size_68020);
        active_speed = cost_speed_68020;
        active_size  = cost_size_68020;
      }
    else if (m68k_tune == u68030)
      {
        init_cost_speed_68030 (cost_speed_68030);
        init_cost_size_68030  (cost_size_68030);
        active_speed = cost_speed_68030;
        active_size  = cost_size_68030;
      }
    else if (m68k_tune == u68040)
      {
        init_cost_speed_68040 (cost_speed_68040);
        init_cost_size_68040  (cost_size_68040);
        active_speed = cost_speed_68040;
        active_size  = cost_size_68040;
      }
    else
      {
        init_cost_speed_68080 (cost_speed_68080);
        init_cost_size_68080  (cost_size_68080);
        active_speed = cost_speed_68080;
        active_size  = cost_size_68080;
      }
}

/* ============================================
   Override loader - fills the active table only
   ============================================ */

static void
load_cost_overrides (const char *filename, int table[])
{
    FILE *f = fopen (filename, "r");
    if (!f)
        return;

    char line[256];
    int  lineno = 0;

    while (fgets (line, sizeof (line), f))
      {
        char *p = line;
        lineno++;

        while (*p == ' ' || *p == '\t')
          p++;

        if (*p == '#' || *p == '\n' || *p == '\r' || *p == 0)
          continue;

        char name[128];
        int  value;

        if (sscanf (p, " %127[^= \t] = %d", name, &value) != 2)
          {
            fprintf (stderr, "%s:%d: syntax error: %s", filename, lineno, line);
            continue;
          }

        for (char *q = name; *q; q++)
          if (*q >= 'A' && *q <= 'Z')
            *q += 0x20;

        int found = 0;
        for (size_t i = 0; i < sizeof (cost_map) / sizeof (cost_map[0]); i++)
          {
            if (strcmp (cost_map[i].name, name) == 0)
              {
                table[cost_map[i].index] = value;
                found = 1;
                break;
              }
          }

        if (!found)
          fprintf (stderr, "%s:%d: unknown cost name '%s'\n",
                   filename, lineno, name);
      }

    fclose (f);
}

/* ============================================
   One-time initialisation
   ============================================ */

static void
m68k_init_costs (bool speed ATTRIBUTE_UNUSED)
{
    /* 1. Standardtabellen für ausgewählte CPU befüllen und aktivieren */
    m68k_select_cost_tables ();

    /* 2. Erst danach eventuelle Overrides drüberladen */
    const char *env = getenv ("M68K_COSTS_FILE");
    if (env && *env)
      {
        load_cost_overrides (env, active_speed);
        load_cost_overrides (env, active_size);
        return;
      }

    /* Look for override files in the current directory */
    load_cost_overrides ("m68k-costs-speed.txt", active_speed);
    load_cost_overrides ("m68k-costs-size.txt",  active_size);
}

/* ============================================
   Drop-in access macros - read from active table
   ============================================ */

#define COST_TABLE  (speed ? active_speed : active_size)

#define COST_REG                (COST_TABLE[IDX_REG])
#define COST_MEM_PLUS_REG_DISP  (COST_TABLE[IDX_MEM_PLUS_REG_DISP])
#define COST_MEM_PLUS_REG_REG   (COST_TABLE[IDX_MEM_PLUS_REG_REG])
#define COST_MEM_OTHER          (COST_TABLE[IDX_MEM_OTHER])
#define COST_CONST_INT_Q        (COST_TABLE[IDX_CONST_INT_Q])
#define COST_CONST_INT_W        (COST_TABLE[IDX_CONST_INT_W])
#define COST_CONST_INT_L        (COST_TABLE[IDX_CONST_INT_L])
#define COST_CONST_DOUBLE       (COST_TABLE[IDX_CONST_DOUBLE])
#define COST_SYMBOL             (COST_TABLE[IDX_SYMBOL])
#define COST_PLUS_REG_REG       (COST_TABLE[IDX_PLUS_REG_REG])
#define COST_PLUS_REG_CONSTQ    (COST_TABLE[IDX_PLUS_REG_CONSTQ])
#define COST_PLUS_REG_CONSTW    (COST_TABLE[IDX_PLUS_REG_CONSTW])
#define COST_PLUS_REG_CONSTL    (COST_TABLE[IDX_PLUS_REG_CONSTL])
#define COST_PLUS_OTHER         (COST_TABLE[IDX_PLUS_OTHER])
#define COST_LOGIC_REG_CONST    (COST_TABLE[IDX_LOGIC_REG_CONST])
#define COST_SHIFT_CONST        (COST_TABLE[IDX_SHIFT_CONST])
#define COST_SHIFT_CONST_W      (COST_TABLE[IDX_SHIFT_CONST_W])
#define COST_BRANCH             (COST_TABLE[IDX_BRANCH])
#define COST_SET_REG_REG        (COST_TABLE[IDX_SET_REG_REG])
#define COST_CALL_OTHER         (COST_TABLE[IDX_CALL_OTHER])

#define COST_MULU_L             (COST_TABLE[IDX_MULU_L] * 2)
#define COST_MULU_W             (COST_TABLE[IDX_MULU_W])
#define COST_DIV_L              (COST_TABLE[IDX_DIV_L])
#define COST_DIV_W              (COST_TABLE[IDX_DIV_W])
#define COST_ADD_L              (COST_TABLE[IDX_ADD_L])
#define COST_SUB_L              (COST_TABLE[IDX_SUB_L])
#define COST_MOVE_L             (COST_TABLE[IDX_MOVE_L])
#define COST_MOVEQ              (COST_TABLE[IDX_MOVEQ])

/* Base + per-shift term; the per-shift constant is CPU-specific. */
#define COST_LSL_SHIFT(shift)   \
    (COST_TABLE[IDX_LSL_SHIFT] + (shift) * m68k_lsl_shift_per_step ())

static int
m68k_lsl_shift_per_step (void)
{
    if (TUNE_68000_10)                      return 2;
    if (m68k_tune == u68020 || m68k_tune == u68020_40) return 2;
    if (m68k_tune == u68030)                return 2;
    if (m68k_tune == u68040)                return 0;
    return 1;                               /* 68080 */
}

/* ============================================
   MULT helpers - the two different formulas
   ============================================ */

static int
m68k_mult_const_cost_common (HOST_WIDE_INT n, rtx dst, machine_mode mode ATTRIBUTE_UNUSED, bool speed ATTRIBUTE_UNUSED)
{
    if (n == 0 || n == 1)
        return COST_MOVEQ;

    unsigned HOST_WIDE_INT un = (n < 0) ? -(unsigned HOST_WIDE_INT) n
                                        : (unsigned HOST_WIDE_INT) n;

    if (n > 0)
      {
        int shift = exact_log2 (un);
        if (shift >= 0)
            return COST_LSL_SHIFT (shift);
      }

    if (n > 0 && un > 1 && (un & (un - 1)) == 1)
      {
        int shift = exact_log2 (un - 1);
        if (shift >= 0)
            return COST_LSL_SHIFT (shift) + COST_ADD_L;
      }

    if (n > 0 && un > 2 && (un & (un + 1)) == 0)
      {
        int shift = exact_log2 (un + 1);
        if (shift >= 0)
            return COST_LSL_SHIFT (shift) + COST_SUB_L;
      }

    int bits = 0;
    int l = 0;
    HOST_WIDE_INT nn = n;

    if (nn > 0)
      {
        if (GET_CODE (dst) == ZERO_EXTEND || REG_P (dst))
          {
            while (nn)
              {
                if (nn & 1) ++bits;
                nn >>= 1;
              }
            if (bits == 1 && REG_P (dst))
                return COST_MOVEQ;
          }
        else
          {
            while (nn || l)
              {
                if ((nn & 1) != l) { l = !l; ++bits; }
                nn >>= 1;
              }
          }
        return 12 + bits;
      }
    return -1;
}

static int
m68k_mult_const_cost_68000 (HOST_WIDE_INT n, rtx a, machine_mode mode, bool speed ATTRIBUTE_UNUSED)
{
    if (n > 0)
      {
        int shift = exact_log2 (n);
        if (shift >= 0)
            return COST_LSL_SHIFT (shift);
      }

    int f = (GET_MODE_SIZE (mode) > 2) ? 180 : 0;
    HOST_WIDE_INT i = n;

    if (i > 0)
      {
        int bits = 0;
        int transitions = 0;
        int last = 0;
        HOST_WIDE_INT t = i;

        if (GET_CODE (a) == ZERO_EXTEND)
          {
            while (t) { bits += t & 1; t >>= 1; }
            f = 24 + bits * 6;
          }
        else
          {
            while (t || last)
              {
                int bit = t & 1;
                if (bit != last) { transitions++; last = bit; }
                t >>= 1;
              }
            f = 28 + transitions * 7;
          }

        if (GET_MODE_SIZE (mode) > 2)
            f = (f * 3) / 2;
      }
    return f;
}

/* ============================================
   Shared engine
   ============================================ */

static bool
m68k_costs_engine (rtx x,
                   machine_mode mode,
                   int outer_code ATTRIBUTE_UNUSED,
                   int opno ATTRIBUTE_UNUSED,
                   int *total,
                   bool speed)
{
    int code = GET_CODE (x);
    int total2;

    switch (code)
      {
      case PRE_DEC:
      case POST_INC:
      case IF_THEN_ELSE:
      case ZERO_EXTEND:
      case SIGN_EXTEND:
      case TRUNCATE:
      case ROTATE:
      case ROTATERT:
      case LABEL_REF:
      case SUBREG:
      case STRICT_LOW_PART:
      case NEG:
      case NOT:
        *total = 0;
        return true;

      case CONST_INT:
        {
          HOST_WIDE_INT v = INTVAL (x);
          if (USE_MOVQ (v))
              *total = COST_CONST_INT_Q;
          else if (v >= -32768 && v <= 32767)
              *total = COST_CONST_INT_W;
          else
              *total = COST_CONST_INT_L;
          return true;
        }

      case CONST_DOUBLE:
        *total = COST_CONST_DOUBLE;
        return true;

      case SYMBOL_REF:
        *total = COST_SYMBOL;
        return true;

      case CONST:
        {
          rtx inner = XEXP (x, 0);
          if (GET_CODE (inner) == PLUS
              && SYMBOL_REF_P (XEXP (inner, 0))
              && CONST_INT_P (XEXP (inner, 1)))
              *total = COST_SYMBOL;
          else
              *total = 0;
          return true;
        }

      case REG:
        *total = COST_REG;
        return true;

      case MEM:
        {
          rtx addr = XEXP (x, 0);
          switch (GET_CODE (addr))
            {
            case REG:
            case POST_INC:
            case PRE_DEC:
              *total = 0;
              break;

            case PLUS:
              {
                rtx a = XEXP (addr, 0);
                rtx b = XEXP (addr, 1);
                if (REG_P (a) && CONST_INT_P (b))
                  {
                    HOST_WIDE_INT off = INTVAL (b);
                    if (off >= -32768 && off <= 32767)
                        *total = COST_MEM_PLUS_REG_DISP;
                    else
                        *total = COST_MEM_PLUS_REG_REG;
                  }
                else if (REG_P (a) && REG_P (b))
                    *total = COST_MEM_PLUS_REG_REG;
                else
                    *total = COST_MEM_OTHER;
                break;
              }

            default:
              *total = COST_MEM_OTHER;
              break;
            }

          if (GET_MODE_SIZE (mode) > 2)
              *total += 2;
          return true;
        }

      case PLUS:
      case MINUS:
        {
          rtx a = XEXP (x, 0);
          rtx b = XEXP (x, 1);

          if (REG_P (a) && REG_P (b))
            {
              *total = COST_PLUS_REG_REG;
              return true;
            }

          if (REG_P (a) && CONST_INT_P (b))
            {
              HOST_WIDE_INT v = INTVAL (b);
              if (v >= -8 && v <= 8)
                {
                  *total = COST_PLUS_REG_CONSTQ;
                  return true;
                }
              if (REGNO (a) == SP_REG)
                {
                  *total = 8;
                  return true;
                }
              *total = GET_MODE_SIZE (mode) > 2
                       ? COST_PLUS_REG_CONSTL
                       : COST_PLUS_REG_CONSTW;
              return true;
            }

          *total = (GET_CODE (a) == PLUS)
                   ? COST_PLUS_OTHER
                   : COST_PLUS_OTHER / 2;
          return true;
        }

      case AND:
      case IOR:
      case XOR:
      case COMPARE:
        {
          rtx a = XEXP (x, 0);
          rtx b = XEXP (x, 1);

          if (REG_P (a) && REG_P (b))
            {
              *total = (code == XOR) ? 0 : 1;
              return true;
            }
          if ((REG_P (a) && CONST_INT_P (b))
              || (REG_P (b) && CONST_INT_P (a)))
            {
              *total = GET_MODE_SIZE (mode) > 2
                       ? COST_LOGIC_REG_CONST + 2
                       : COST_LOGIC_REG_CONST;
              return true;
            }
          *total = 0;
          return true;
        }

      case ASHIFT:
      case ASHIFTRT:
      case LSHIFTRT:
        {
          rtx a = XEXP (x, 0);
          rtx b = XEXP (x, 1);
          if (REG_P (a) && CONST_INT_P (b))
            {
              *total = GET_MODE_SIZE (mode) > 2
                       ? COST_SHIFT_CONST
                       : COST_SHIFT_CONST_W;
              return true;
            }
          *total = 0;
          return true;
        }

      case MULT:
        {
          rtx dst = XEXP (x, 0);
          rtx src = XEXP (x, 1);

          if (CONST_INT_P (src))
            {
              HOST_WIDE_INT n = INTVAL (src);
              int c = TUNE_68000_10
                        ? m68k_mult_const_cost_68000 (n, dst, mode, speed)
                        : m68k_mult_const_cost_common (n, dst, mode, speed);
              if (c >= 0)
                {
                  *total = c;
                  return true;
                }
            }

          *total = GET_MODE_SIZE (mode) > 2 ? COST_MULU_L : COST_MULU_W;
          return true;
        }

      case DIV:
      case UDIV:
      case MOD:
      case UMOD:
        *total = GET_MODE_SIZE (mode) > 2 ? COST_DIV_L : COST_DIV_W;
        return true;

      case EQ:
      case NE:
      case LT:
      case LE:
      case GT:
      case GE:
      case LTU:
      case LEU:
      case GTU:
      case GEU:
        *total = COST_BRANCH;
        return true;

      case SET:
        {
          rtx dest = XEXP (x, 0);
          rtx src = XEXP (x, 1);

          if (REG_P (dest) && REG_P (src))
            {
              *total = COST_SET_REG_REG;
              return true;
            }

          if (!m68k_costs_engine (dest, mode, code, 0, total, speed))
              return false;
          if (!m68k_costs_engine (src, mode, code, 1, &total2, speed))
              return false;
          *total += total2;

          if (CONST_INT_P (src) && INTVAL (src) == 0)
            {
              if (REG_P (dest))
                  *total = 0;
              else if (MEM_P (dest))
                  *total = 0;
            }
          return true;
        }

      case CALL:
        {
          rtx mem = XEXP (x, 0);
          rtx b = XEXP (mem, 0);
          if (REG_P (b) || GET_CODE (b) == PLUS)
              *total = 0;
          else
              *total = COST_CALL_OTHER;
          return true;
        }

      default:
        *total = 4;
        return true;
      }
}

/*
 * Original costs
 */

M68K_CONST_METHOD
m68k_const_method (HOST_WIDE_INT i)
{
  unsigned u;

  if (USE_MOVQ (i))
    return MOVQ;

  if (!TARGET_COLDFIRE)
    {
      if (USE_MOVQ (i ^ 0xff))
	return NOTB;
      if (USE_MOVQ (i ^ 0xffff))
	return NOTW;
      if (i == -65408)
	return NEGW;
    }

  u = i;
  if (USE_MOVQ ((u >> 16) | (u << 16)))
    return SWAP;

  if (TARGET_ISAB)
    {
      if (i >= 0 && i <= 65535)
	return MVZ;
      if (i >= -32768 && i <= 32767)
	return MVS;
    }

  return MOVL;
}

static int
const_int_cost (HOST_WIDE_INT i)
{
  switch (m68k_const_method (i))
    {
    case MOVQ:
      return 0;
    case MVZ:
    case MVS:
    case NOTB:
    case NOTW:
    case NEGW:
    case SWAP:
      return 1;
    case MOVL:
      return 2;
    default:
      gcc_unreachable ();
    }
}

static bool
m68k_rtx_costs (rtx x, machine_mode mode, int outer_code,
		int opno ATTRIBUTE_UNUSED,
		int *total, bool speed ATTRIBUTE_UNUSED)
{
  int code = GET_CODE (x);

  switch (code)
    {
    case CONST_INT:
      if (x == const0_rtx)
	*total = 0;
      else
        *total = const_int_cost (INTVAL (x));
      return true;

    case CONST:
    case LABEL_REF:
    case SYMBOL_REF:
      *total = 3;
      return true;

    case CONST_DOUBLE:
      if ((GET_RTX_CLASS (outer_code) == RTX_COMPARE
	   || GET_RTX_CLASS (outer_code) == RTX_COMM_COMPARE)
          && (x == CONST0_RTX (SFmode) || x == CONST0_RTX (DFmode)))
	*total = 4;
      else
	*total = 5;
      return true;

#define MULL_COST				\
  (TUNE_68060 ? 2				\
   : TUNE_68040 ? 5				\
   : (TUNE_CFV2 && TUNE_EMAC) ? 3		\
   : (TUNE_CFV2 && TUNE_MAC) ? 4		\
   : TUNE_CFV2 ? 8				\
   : TARGET_COLDFIRE ? 3 : 13)

#define MULW_COST				\
  (TUNE_68060 ? 2				\
   : TUNE_68040 ? 3				\
   : TUNE_68000_10 ? 5				\
   : (TUNE_CFV2 && TUNE_EMAC) ? 3		\
   : (TUNE_CFV2 && TUNE_MAC) ? 2		\
   : TUNE_CFV2 ? 8				\
   : TARGET_COLDFIRE ? 2 : 8)

#define DIVW_COST				\
  (TARGET_CF_HWDIV ? 11				\
   : TUNE_68000_10 || TARGET_COLDFIRE ? 12 : 27)

    case PLUS:
      if (mode == SImode
	  && GET_CODE (XEXP (x, 1)) == REG
	  && GET_CODE (XEXP (x, 0)) == MULT
	  && GET_CODE (XEXP (XEXP (x, 0), 0)) == REG
	  && GET_CODE (XEXP (XEXP (x, 0), 1)) == CONST_INT
	  && (INTVAL (XEXP (XEXP (x, 0), 1)) == 2
	      || INTVAL (XEXP (XEXP (x, 0), 1)) == 4
	      || INTVAL (XEXP (XEXP (x, 0), 1)) == 8))
	{
	    *total = COSTS_N_INSNS (TARGET_COLDFIRE ? 2 : 3);
	    return true;
	}
      return false;

    case ASHIFT:
    case ASHIFTRT:
    case LSHIFTRT:
      if (TUNE_68060)
	{
          *total = COSTS_N_INSNS(1);
	  return true;
	}
      if (TUNE_68000_10)
        {
	  if (GET_CODE (XEXP (x, 1)) == CONST_INT)
	    {
	      if (INTVAL (XEXP (x, 1)) < 16)
	        *total = COSTS_N_INSNS (2) + INTVAL (XEXP (x, 1)) / 2;
	      else
	        *total = COSTS_N_INSNS (4) + (INTVAL (XEXP (x, 1)) - 16) / 2;
	    }
	  else
	    *total = COSTS_N_INSNS (10);
	  return true;
        }
      if (GET_CODE (XEXP (x, 1)) == CONST_INT
	  && (INTVAL (XEXP (x, 1)) == 16))
	{
	  *total = COSTS_N_INSNS (2);
	  return true;
	}
      if (GET_CODE (XEXP (x, 1)) == CONST_INT
	  && !(INTVAL (XEXP (x, 1)) > 0
	       && INTVAL (XEXP (x, 1)) <= 8))
	{
	  *total = COSTS_N_INSNS (TARGET_COLDFIRE ? 1 : 3);
	  return true;
	}
      return false;

    case MULT:
      if ((GET_CODE (XEXP (x, 0)) == ZERO_EXTEND
	   || GET_CODE (XEXP (x, 0)) == SIGN_EXTEND)
	  && mode == SImode)
        *total = COSTS_N_INSNS (MULW_COST);
      else if (mode == QImode || mode == HImode)
        *total = COSTS_N_INSNS (MULW_COST);
      else
        *total = COSTS_N_INSNS (MULL_COST);
      return true;

    case DIV:
    case UDIV:
    case MOD:
    case UMOD:
      if (mode == QImode || mode == HImode)
        *total = COSTS_N_INSNS (DIVW_COST);
      else if (TARGET_CF_HWDIV)
        *total = COSTS_N_INSNS (18);
      else
	*total = COSTS_N_INSNS (43);
      return true;

    case ZERO_EXTRACT:
      if (GET_RTX_CLASS (outer_code) == RTX_COMPARE
	  || GET_RTX_CLASS (outer_code) == RTX_COMM_COMPARE)
        *total = 0;
      return false;

    default:
      return false;
    }
}

/* ============================================
   Exported entry point
   ============================================ */

bool
m68k_costs (rtx x,
	    machine_mode mode,
	    int outer_code ATTRIBUTE_UNUSED,
	    int opno ATTRIBUTE_UNUSED,
	    int *total,
	    bool speed)
{
    static bool initialized;
    static bool original_costs;
    if (!initialized)
      {
        initialized = true;

        original_costs = getenv("M68K_ORIGINAL_COSTS") != 0;
        if (!original_costs)
        	m68k_init_costs (speed);
      }
    if (original_costs)
    	return m68k_rtx_costs(x, mode, outer_code, opno, total, speed);
    return m68k_costs_engine (x, mode, outer_code, opno, total, speed);
}
