// range 0x8021D2C4-0x8021D358 (148B). Byte-identical.
#include "types.h"
#include "structs.h"

extern char lbl_802A83F8[];
s32 fn_8021D454(s32 arg0, CStruct *out, s32 flag);
s32 fn_8021D4E8(s32 arg0, CStruct *out, s32 flag);

typedef struct Rec {
    s32 unk0;
    s32 unk4;
    char *unk8;
} Rec;

/* r4 is reserved for the record pointer: the register home must survive the
 * stores and the calls, which a function-local pin does not reproduce. */
register Rec *q __asm__("r4");

typedef struct Entry {
    s32 pad[7];
    s32 id;
} Entry;

void *fn_8021D2C4(s32 arg0, s32 arg1_) {
    register s32 arg1 __asm__("r29") = arg1_;
    Entry *entry;
    Rec *home;
    Rec rec;

    q = &rec;
    q->unk8 = lbl_802A83F8;
    q->unk4 = 0;
    home = q;
    entry = (Entry *)fn_8021D454(arg0, (CStruct *)q, 1);
    if (entry != NULL) {
        do {
            if (entry->id == arg1) {
                home->unk8 = lbl_802A83F8;
                return entry;
            }
            entry = (Entry *)fn_8021D4E8(arg0, (CStruct *)&rec, 1);
        } while (entry != NULL);
    }
    home->unk8 = lbl_802A83F8;
    return NULL;
}
