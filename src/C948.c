#include "common.h"
#include "C948.h"
#include "4214.h"

/* A rectangle of a colour, semi-transparent with arg4, after a texture
   page of 0. */
void func_8001C148(u8 r, u8 g, u8 b, UnkStruct_8001C214 *rect, u8 arg4) {
    UnkStruct_8009FA90 *p;

    p = D_8009FA90 < D_8009F9C0 ? D_8009FA90++ : D_8009FA90;
    setaddr(&p->tpage, 0);
    setlen(&p->tpage, 1);
    p->tpage.code[0] = 0xE1000000;
    p = D_8009FA90 < D_8009F9C0 ? D_8009FA90++ : D_8009FA90;
    p->tile.tag.code = 0x60;
    setaddr(&p->tile, 0);
    setlen(&p->tile, 3);
    if (arg4) {
        p->tile.tag.code = 0x62;
    }
    p->tile.tag.r0 = r;
    p->tile.tag.g0 = g;
    p->tile.tag.b0 = b;
    p->tile.unk8.unk0[0] = rect->unk0[0];
    p->tile.unk8.unk0[1] = rect->unk0[1];
}

void func_8001C214(u32 colour, s32 x, s32 y, s32 w, s32 h, u8 arg5) {
    UnkStruct_8001C214 rect;

    rect.rect.x = x >> 1;
    rect.rect.y = y >> 1;
    rect.rect.w = w >> 1;
    rect.rect.h = h >> 1;
    func_8001C148((colour >> 8) & 0x7C, (colour >> 3) & 0x7C, (colour & 0x1F) << 2, &rect, arg5);
}
