#include "common.h"
#include "psyq/libgte.h"
#include "psyq/gte.h"
#include "4214.h"
#include "game/model.h"
#include "A104.h"
#include "A16C.h"
#include "A874.h"
#include "text0.h"
#include "CA7C.h"
#include "EB18.h"
#include "550BC.h"

/* A model's normals turned: eu and de make them face down a little. */
#if VERSION_EU
#define LIGHT_NORMALS func_8001016C_eu
#elif VERSION_DE
#define LIGHT_NORMALS func_8001016C_de
#else
#define LIGHT_NORMALS func_8001010C
#endif

/* .data */

/* A direction (func_80013C80 turns it by the current view's rotation into
   D_800A02E0).  Global: the first of .data, which libpress's data points
   at (with .data's size, as for .text and .bss). */
UnkStruct_80044610 D_8009A228 = { 0x6FBA, 0xDF75, 0x37DD };

/* A quarter of a sine wave, 0 to 0x8000 (1.0 is 0x10000 once doubled):
   func_8001846C's and func_80018534's. */
static u16 D_8009A234[0x401] = {
    0, 0x32, 0x65, 0x97, 0xC9, 0xFB, 0x12E, 0x160,
    0x192, 0x1C4, 0x1F7, 0x229, 0x25B, 0x28D, 0x2C0, 0x2F2,
    0x324, 0x356, 0x389, 0x3BB, 0x3ED, 0x41F, 0x452, 0x484,
    0x4B6, 0x4E8, 0x51B, 0x54D, 0x57F, 0x5B1, 0x5E3, 0x616,
    0x648, 0x67A, 0x6AC, 0x6DE, 0x711, 0x743, 0x775, 0x7A7,
    0x7D9, 0x80C, 0x83E, 0x870, 0x8A2, 0x8D4, 0x906, 0x938,
    0x96B, 0x99D, 0x9CF, 0xA01, 0xA33, 0xA65, 0xA97, 0xAC9,
    0xAFB, 0xB2D, 0xB60, 0xB92, 0xBC4, 0xBF6, 0xC28, 0xC5A,
    0xC8C, 0xCBE, 0xCF0, 0xD22, 0xD54, 0xD86, 0xDB8, 0xDEA,
    0xE1C, 0xE4E, 0xE80, 0xEB2, 0xEE4, 0xF15, 0xF47, 0xF79,
    0xFAB, 0xFDD, 0x100F, 0x1041, 0x1073, 0x10A4, 0x10D6, 0x1108,
    0x113A, 0x116C, 0x119E, 0x11CF, 0x1201, 0x1233, 0x1265, 0x1296,
    0x12C8, 0x12FA, 0x132B, 0x135D, 0x138F, 0x13C1, 0x13F2, 0x1424,
    0x1455, 0x1487, 0x14B9, 0x14EA, 0x151C, 0x154D, 0x157F, 0x15B1,
    0x15E2, 0x1614, 0x1645, 0x1677, 0x16A8, 0x16DA, 0x170B, 0x173C,
    0x176E, 0x179F, 0x17D1, 0x1802, 0x1833, 0x1865, 0x1896, 0x18C7,
    0x18F9, 0x192A, 0x195B, 0x198D, 0x19BE, 0x19EF, 0x1A20, 0x1A51,
    0x1A83, 0x1AB4, 0x1AE5, 0x1B16, 0x1B47, 0x1B78, 0x1BA9, 0x1BDA,
    0x1C0C, 0x1C3D, 0x1C6E, 0x1C9F, 0x1CD0, 0x1D01, 0x1D31, 0x1D62,
    0x1D93, 0x1DC4, 0x1DF5, 0x1E26, 0x1E57, 0x1E88, 0x1EB8, 0x1EE9,
    0x1F1A, 0x1F4B, 0x1F7B, 0x1FAC, 0x1FDD, 0x200E, 0x203E, 0x206F,
    0x209F, 0x20D0, 0x2101, 0x2131, 0x2162, 0x2192, 0x21C3, 0x21F3,
    0x2224, 0x2254, 0x2284, 0x22B5, 0x22E5, 0x2316, 0x2346, 0x2376,
    0x23A7, 0x23D7, 0x2407, 0x2437, 0x2467, 0x2498, 0x24C8, 0x24F8,
    0x2528, 0x2558, 0x2588, 0x25B8, 0x25E8, 0x2618, 0x2648, 0x2678,
    0x26A8, 0x26D8, 0x2708, 0x2738, 0x2768, 0x2797, 0x27C7, 0x27F7,
    0x2827, 0x2856, 0x2886, 0x28B6, 0x28E5, 0x2915, 0x2945, 0x2974,
    0x29A4, 0x29D3, 0x2A03, 0x2A32, 0x2A62, 0x2A91, 0x2AC1, 0x2AF0,
    0x2B1F, 0x2B4F, 0x2B7E, 0x2BAD, 0x2BDC, 0x2C0C, 0x2C3B, 0x2C6A,
    0x2C99, 0x2CC8, 0x2CF7, 0x2D26, 0x2D55, 0x2D84, 0x2DB3, 0x2DE2,
    0x2E11, 0x2E40, 0x2E6F, 0x2E9E, 0x2ECC, 0x2EFB, 0x2F2A, 0x2F59,
    0x2F87, 0x2FB6, 0x2FE5, 0x3013, 0x3042, 0x3070, 0x309F, 0x30CD,
    0x30FC, 0x312A, 0x3159, 0x3187, 0x31B5, 0x31E4, 0x3212, 0x3240,
    0x326E, 0x329D, 0x32CB, 0x32F9, 0x3327, 0x3355, 0x3383, 0x33B1,
    0x33DF, 0x340D, 0x343B, 0x3469, 0x3497, 0x34C4, 0x34F2, 0x3520,
    0x354E, 0x357B, 0x35A9, 0x35D7, 0x3604, 0x3632, 0x365F, 0x368D,
    0x36BA, 0x36E8, 0x3715, 0x3742, 0x3770, 0x379D, 0x37CA, 0x37F7,
    0x3825, 0x3852, 0x387F, 0x38AC, 0x38D9, 0x3906, 0x3933, 0x3960,
    0x398D, 0x39BA, 0x39E7, 0x3A13, 0x3A40, 0x3A6D, 0x3A9A, 0x3AC6,
    0x3AF3, 0x3B20, 0x3B4C, 0x3B79, 0x3BA5, 0x3BD2, 0x3BFE, 0x3C2A,
    0x3C57, 0x3C83, 0x3CAF, 0x3CDC, 0x3D08, 0x3D34, 0x3D60, 0x3D8C,
    0x3DB8, 0x3DE4, 0x3E10, 0x3E3C, 0x3E68, 0x3E94, 0x3EC0, 0x3EEC,
    0x3F17, 0x3F43, 0x3F6F, 0x3F9A, 0x3FC6, 0x3FF1, 0x401D, 0x4048,
    0x4074, 0x409F, 0x40CB, 0x40F6, 0x4121, 0x414D, 0x4178, 0x41A3,
    0x41CE, 0x41F9, 0x4224, 0x424F, 0x427A, 0x42A5, 0x42D0, 0x42FB,
    0x4326, 0x4351, 0x437B, 0x43A6, 0x43D1, 0x43FB, 0x4426, 0x4450,
    0x447B, 0x44A5, 0x44D0, 0x44FA, 0x4524, 0x454F, 0x4579, 0x45A3,
    0x45CD, 0x45F7, 0x4621, 0x464B, 0x4675, 0x469F, 0x46C9, 0x46F3,
    0x471D, 0x4747, 0x4770, 0x479A, 0x47C4, 0x47ED, 0x4817, 0x4840,
    0x486A, 0x4893, 0x48BD, 0x48E6, 0x490F, 0x4939, 0x4962, 0x498B,
    0x49B4, 0x49DD, 0x4A06, 0x4A2F, 0x4A58, 0x4A81, 0x4AAA, 0x4AD3,
    0x4AFB, 0x4B24, 0x4B4D, 0x4B75, 0x4B9E, 0x4BC7, 0x4BEF, 0x4C17,
    0x4C40, 0x4C68, 0x4C91, 0x4CB9, 0x4CE1, 0x4D09, 0x4D31, 0x4D59,
    0x4D81, 0x4DA9, 0x4DD1, 0x4DF9, 0x4E21, 0x4E49, 0x4E71, 0x4E98,
    0x4EC0, 0x4EE8, 0x4F0F, 0x4F37, 0x4F5E, 0x4F85, 0x4FAD, 0x4FD4,
    0x4FFB, 0x5023, 0x504A, 0x5071, 0x5098, 0x50BF, 0x50E6, 0x510D,
    0x5134, 0x515B, 0x5181, 0x51A8, 0x51CF, 0x51F5, 0x521C, 0x5243,
    0x5269, 0x5290, 0x52B6, 0x52DC, 0x5303, 0x5329, 0x534F, 0x5375,
    0x539B, 0x53C1, 0x53E7, 0x540D, 0x5433, 0x5459, 0x547F, 0x54A4,
    0x54CA, 0x54F0, 0x5515, 0x553B, 0x5560, 0x5586, 0x55AB, 0x55D0,
    0x55F6, 0x561B, 0x5640, 0x5665, 0x568A, 0x56AF, 0x56D4, 0x56F9,
    0x571E, 0x5743, 0x5767, 0x578C, 0x57B1, 0x57D5, 0x57FA, 0x581E,
    0x5843, 0x5867, 0x588C, 0x58B0, 0x58D4, 0x58F8, 0x591C, 0x5940,
    0x5964, 0x5988, 0x59AC, 0x59D0, 0x59F4, 0x5A18, 0x5A3B, 0x5A5F,
    0x5A82, 0x5AA6, 0x5AC9, 0x5AED, 0x5B10, 0x5B34, 0x5B57, 0x5B7A,
    0x5B9D, 0x5BC0, 0x5BE3, 0x5C06, 0x5C29, 0x5C4C, 0x5C6F, 0x5C91,
    0x5CB4, 0x5CD7, 0x5CF9, 0x5D1C, 0x5D3E, 0x5D61, 0x5D83, 0x5DA5,
    0x5DC8, 0x5DEA, 0x5E0C, 0x5E2E, 0x5E50, 0x5E72, 0x5E94, 0x5EB6,
    0x5ED7, 0x5EF9, 0x5F1B, 0x5F3C, 0x5F5E, 0x5F80, 0x5FA1, 0x5FC2,
    0x5FE4, 0x6005, 0x6026, 0x6047, 0x6068, 0x6089, 0x60AA, 0x60CB,
    0x60EC, 0x610D, 0x612E, 0x614E, 0x616F, 0x6190, 0x61B0, 0x61D1,
    0x61F1, 0x6211, 0x6232, 0x6252, 0x6272, 0x6292, 0x62B2, 0x62D2,
    0x62F2, 0x6312, 0x6332, 0x6351, 0x6371, 0x6391, 0x63B0, 0x63D0,
    0x63EF, 0x640F, 0x642E, 0x644D, 0x646C, 0x648B, 0x64AB, 0x64CA,
    0x64E9, 0x6507, 0x6526, 0x6545, 0x6564, 0x6582, 0x65A1, 0x65C0,
    0x65DE, 0x65FC, 0x661B, 0x6639, 0x6657, 0x6675, 0x6693, 0x66B2,
    0x66D0, 0x66ED, 0x670B, 0x6729, 0x6747, 0x6764, 0x6782, 0x67A0,
    0x67BD, 0x67DA, 0x67F8, 0x6815, 0x6832, 0x6850, 0x686D, 0x688A,
    0x68A7, 0x68C4, 0x68E0, 0x68FD, 0x691A, 0x6937, 0x6953, 0x6970,
    0x698C, 0x69A9, 0x69C5, 0x69E1, 0x69FD, 0x6A1A, 0x6A36, 0x6A52,
    0x6A6E, 0x6A89, 0x6AA5, 0x6AC1, 0x6ADD, 0x6AF8, 0x6B14, 0x6B30,
    0x6B4B, 0x6B66, 0x6B82, 0x6B9D, 0x6BB8, 0x6BD3, 0x6BEE, 0x6C09,
    0x6C24, 0x6C3F, 0x6C5A, 0x6C75, 0x6C8F, 0x6CAA, 0x6CC4, 0x6CDF,
    0x6CF9, 0x6D14, 0x6D2E, 0x6D48, 0x6D62, 0x6D7C, 0x6D96, 0x6DB0,
    0x6DCA, 0x6DE4, 0x6DFE, 0x6E17, 0x6E31, 0x6E4A, 0x6E64, 0x6E7D,
    0x6E97, 0x6EB0, 0x6EC9, 0x6EE2, 0x6EFB, 0x6F14, 0x6F2D, 0x6F46,
    0x6F5F, 0x6F78, 0x6F90, 0x6FA9, 0x6FC2, 0x6FDA, 0x6FF2, 0x700B,
    0x7023, 0x703B, 0x7053, 0x706B, 0x7083, 0x709B, 0x70B3, 0x70CB,
    0x70E3, 0x70FA, 0x7112, 0x712A, 0x7141, 0x7158, 0x7170, 0x7187,
    0x719E, 0x71B5, 0x71CC, 0x71E3, 0x71FA, 0x7211, 0x7228, 0x723F,
    0x7255, 0x726C, 0x7282, 0x7299, 0x72AF, 0x72C5, 0x72DC, 0x72F2,
    0x7308, 0x731E, 0x7334, 0x734A, 0x735F, 0x7375, 0x738B, 0x73A0,
    0x73B6, 0x73CB, 0x73E1, 0x73F6, 0x740B, 0x7421, 0x7436, 0x744B,
    0x7460, 0x7475, 0x7489, 0x749E, 0x74B3, 0x74C7, 0x74DC, 0x74F0,
    0x7505, 0x7519, 0x752D, 0x7542, 0x7556, 0x756A, 0x757E, 0x7592,
    0x75A6, 0x75B9, 0x75CD, 0x75E1, 0x75F4, 0x7608, 0x761B, 0x762E,
    0x7642, 0x7655, 0x7668, 0x767B, 0x768E, 0x76A1, 0x76B4, 0x76C7,
    0x76D9, 0x76EC, 0x76FE, 0x7711, 0x7723, 0x7736, 0x7748, 0x775A,
    0x776C, 0x777E, 0x7790, 0x77A2, 0x77B4, 0x77C6, 0x77D8, 0x77E9,
    0x77FB, 0x780C, 0x781E, 0x782F, 0x7840, 0x7851, 0x7863, 0x7874,
    0x7885, 0x7895, 0x78A6, 0x78B7, 0x78C8, 0x78D8, 0x78E9, 0x78F9,
    0x790A, 0x791A, 0x792A, 0x793A, 0x794A, 0x795B, 0x796A, 0x797A,
    0x798A, 0x799A, 0x79AA, 0x79B9, 0x79C9, 0x79D8, 0x79E7, 0x79F7,
    0x7A06, 0x7A15, 0x7A24, 0x7A33, 0x7A42, 0x7A51, 0x7A60, 0x7A6E,
    0x7A7D, 0x7A8C, 0x7A9A, 0x7AA8, 0x7AB7, 0x7AC5, 0x7AD3, 0x7AE1,
    0x7AEF, 0x7AFD, 0x7B0B, 0x7B19, 0x7B27, 0x7B34, 0x7B42, 0x7B50,
    0x7B5D, 0x7B6A, 0x7B78, 0x7B85, 0x7B92, 0x7B9F, 0x7BAC, 0x7BB9,
    0x7BC6, 0x7BD3, 0x7BDF, 0x7BEC, 0x7BF9, 0x7C05, 0x7C11, 0x7C1E,
    0x7C2A, 0x7C36, 0x7C42, 0x7C4E, 0x7C5A, 0x7C66, 0x7C72, 0x7C7E,
    0x7C89, 0x7C95, 0x7CA0, 0x7CAC, 0x7CB7, 0x7CC2, 0x7CCE, 0x7CD9,
    0x7CE4, 0x7CEF, 0x7CFA, 0x7D05, 0x7D0F, 0x7D1A, 0x7D25, 0x7D2F,
    0x7D3A, 0x7D44, 0x7D4E, 0x7D58, 0x7D63, 0x7D6D, 0x7D77, 0x7D81,
    0x7D8A, 0x7D94, 0x7D9E, 0x7DA7, 0x7DB1, 0x7DBA, 0x7DC4, 0x7DCD,
    0x7DD6, 0x7DE0, 0x7DE9, 0x7DF2, 0x7DFB, 0x7E03, 0x7E0C, 0x7E15,
    0x7E1E, 0x7E26, 0x7E2F, 0x7E37, 0x7E3F, 0x7E48, 0x7E50, 0x7E58,
    0x7E60, 0x7E68, 0x7E70, 0x7E78, 0x7E7F, 0x7E87, 0x7E8E, 0x7E96,
    0x7E9D, 0x7EA5, 0x7EAC, 0x7EB3, 0x7EBA, 0x7EC1, 0x7EC8, 0x7ECF,
    0x7ED6, 0x7EDD, 0x7EE3, 0x7EEA, 0x7EF0, 0x7EF7, 0x7EFD, 0x7F03,
    0x7F0A, 0x7F10, 0x7F16, 0x7F1C, 0x7F22, 0x7F27, 0x7F2D, 0x7F33,
    0x7F38, 0x7F3E, 0x7F43, 0x7F49, 0x7F4E, 0x7F53, 0x7F58, 0x7F5D,
    0x7F62, 0x7F67, 0x7F6C, 0x7F71, 0x7F75, 0x7F7A, 0x7F7E, 0x7F83,
    0x7F87, 0x7F8B, 0x7F90, 0x7F94, 0x7F98, 0x7F9C, 0x7FA0, 0x7FA3,
    0x7FA7, 0x7FAB, 0x7FAE, 0x7FB2, 0x7FB5, 0x7FB9, 0x7FBC, 0x7FBF,
    0x7FC2, 0x7FC5, 0x7FC8, 0x7FCB, 0x7FCE, 0x7FD1, 0x7FD3, 0x7FD6,
    0x7FD9, 0x7FDB, 0x7FDD, 0x7FE0, 0x7FE2, 0x7FE4, 0x7FE6, 0x7FE8,
    0x7FEA, 0x7FEC, 0x7FED, 0x7FEF, 0x7FF1, 0x7FF2, 0x7FF4, 0x7FF5,
    0x7FF6, 0x7FF7, 0x7FF8, 0x7FF9, 0x7FFA, 0x7FFB, 0x7FFC, 0x7FFD,
    0x7FFE, 0x7FFE, 0x7FFF, 0x7FFF, 0x7FFF, 0x8000, 0x8000, 0x8000,
    0x8000,
};

/* The identity (its rotation sets objects' rotations: 2B10C, 3B290). */
UnkStruct_8009AA38 D_8009AA38 = {
    { { { 0x10000, 0, 0 }, { 0, 0x10000, 0 }, { 0, 0, 0x10000 } } },
    { 0, 0, 0 },
};

/* .sdata: the state of func_80019720. */
static s32 D_8009F214 = 0x89696798;

/* .sbss */

/* A model's normals turned (func_8001010C) and the vertices drawn from
   (func_80013F08). */
static SVECTOR *D_8009F570;
static SVECTOR *D_8009F574;
/* Two blocks func_80013A14 allocates: where the vertices go on the screen
   (0x100 of them) and their flags. */
static UnkStruct_8001047C *D_8009F578;
static u8 *D_8009F57C;
/* Two bytes (func_80013AA0): passed on to the polygons (func_80016A64). */
static u16 D_8009F580;
/* Never used by the code: an unused variable of the original's, which the
   layout has (eu's and de's too). */
static s32 D_8009F584;
/* The list of func_80017994's (its first) and the next one's number. */
static UnkStruct_80017994 *D_8009F588;
static s32 D_8009F58C;
/* The allocator's (func_80017EBC): the boundaries of the free ranges in
   D_8009FA9C's block, the ranges being [D_8009F590[i], D_8009F590[i + 1])
   for odd i; how many boundaries there are, where the last search
   ended, room for how many, and how many make it full. */
static intptr_t *D_8009F590;
static s32 D_8009F594;
static s32 D_8009F598;
static s32 D_8009F59C;
static s32 D_8009F5A0;
/* The block's size at first, and what a block's place in it is a multiple
   of, its size included.  (The port's: the game's structures are larger
   where a pointer is 8 bytes, and need a multiple of 8.) */
#ifdef TARGET_PC
#include "port_heap.h"
#define HEAP_SIZE 0x2B4000
#define BLOCK_ALIGN 8
#else
#define PORT_HEAP_GUARD 0
#define port_heap_take(block, size, room)
#define port_heap_give(block, room)
#define HEAP_SIZE 0x15A000
#define BLOCK_ALIGN 4
#endif
/* Unused, as D_8009F584. */
static s32 D_8009F5A4;

/* .bss: 4214's (no one else's uses them), but they stay in the asm:
   maspsx doesn't align a 12-byte .lcomm in .bss to 8 as ASPSX does
   (D_800A02E0, D_800A02F0). */

/* A model's normals, turned. */
extern SVECTOR D_8009FAE0[0x100];
/* D_8009A228 turned (func_80013C80), and where func_80013F08 puts it for
   func_80013ECC. */
extern UnkStruct_80044610 D_800A02E0;
extern UnkStruct_80044610 D_800A02F0;
/* The matrices of a model's parts (func_80013CB8). */
extern UnkStruct_8009AA38 D_800A0300[8];
/* the GPU primitives being built, 0x34 bytes each, and where they end */
/* The reflections' CLUT << 16 | their texture page (libpad's bss as the
   objects are cut: 5A31C reads it too). */
extern u32 D_800A8EA4;
/* Two tables of 20 values from func_80019720 (func_800197A8), func_80019668's
   and func_800196C4's. */
extern s32 D_800A0480[20];
extern s32 D_800A04D0[20];

/* Commons, gp-relative here: they are wherever the link puts them (in eu
   and de not where us has them). */
s32 *D_8009FA9C; /* the allocator's block (func_80017BE8) */
s32 D_8009F9E8;  /* its size */
UnkStruct_800194DC *D_8009F9D0; /* its pools */
UnkStruct_800194DC *D_8009FA4C;
UnkStruct_800194DC *D_8009FAAC;
u8 *D_8009FA1C; /* 0x400 bytes from func_80013A14 */
/* Where func_80019668 and func_800196C4 are in their tables. */
s32 D_8009F5A8;
s32 D_8009F5AC;
/* func_80019828's table of 0x400 halfwords (A104's func_80019904 reads
   it). */
u16 *D_8009F5B0;

/* A vector's word i, as an s32[3]'s (func_80016A64, func_80017058): the
   loads and stores of their eye are ordered so, not as a struct's. */
#define AXIS(v, i) (((s32 *) &(v))[i])

/* A matrix and its place copied, both as s32[12]s (as COPY_ROTATION in
   4214.h, which copies the rotation alone). */
#define COPY_MATRIX(dst, src)                                                  \
    {                                                                          \
        (dst)[0] = (src)[0];                                                   \
        (dst)[1] = (src)[1];                                                   \
        (dst)[2] = (src)[2];                                                   \
        (dst)[3] = (src)[3];                                                   \
        (dst)[4] = (src)[4];                                                   \
        (dst)[5] = (src)[5];                                                   \
        (dst)[6] = (src)[6];                                                   \
        (dst)[7] = (src)[7];                                                   \
        (dst)[8] = (src)[8];                                                   \
        (dst)[9] = (src)[9];                                                   \
        (dst)[10] = (src)[10];                                                 \
        (dst)[11] = (src)[11];                                                 \
    }

void func_80013A14(void) {
    MATRIX m;

    SetBackColor(0x40, 0x40, 0x40);
    m.m[0][0] = m.m[1][0] = m.m[2][0] = 0x1000;
    m.m[0][1] = m.m[0][2] = m.m[1][1] = m.m[1][2] = m.m[2][1] = m.m[2][2] = 0;
    SetColorMatrix(&m);
    D_8009FA1C = func_80017EBC(0x400, 2);
    D_8009F578 = func_80017EBC(0x800, 2);
    D_8009F57C = func_80017EBC(0x100, 2);
    D_8009F580 = 0;
}

void func_80013AA0(s32 arg0, s32 arg1) {
    D_8009F580 = (arg1 << 8) | arg0;
}

void func_80013AB4(void) {
    func_800181D4(D_8009FA1C);
    func_800181D4(D_8009F578);
    func_800181D4(D_8009F57C);
}

void func_80013AF0(UnkStruct_8003CF6C *inst, UnkStruct_8003CDAC *model, s32 flags) {
    inst->unk0 = model;
    if (model == NULL) {
        inst->unk40 = 0;
        inst->unk44 = 0;
        inst->unk46 = 0;
    } else {
        inst->unk40 = model->unk34->unk8[0].unkC << 4;
        inst->unk44 = inst->unk0->unk34->unk8[0].unk8;
        inst->unk46 = inst->unk0->unk34->unk8[0].unkE;
    }
    inst->unk48 = 0;
    inst->unk4A = 0;
    if (flags & 0x80000) {
        inst->unk4A = 0x10;
    }
    if (flags & 0x8000) {
        inst->unk4A |= 8;
    }
    if (flags & 0x10000) {
        inst->unk4A |= 4;
    }
    if (model != NULL && (model->unkC.unk0 >> 30) & 1) {
        inst->unk4A |= 0x40;
    }
}

void func_80013BD8(UnkStruct_8003CF6C *inst, UnkStruct_8003CDAC *model, s32 flags) {
    func_80013AF0(inst, model, flags);
    if (model != NULL) {
        COPY_ROTATION(inst->unk4.unk0.unk0, (s32 *) &D_8009AA38);
    }
}

void func_80013C80(void) {
#if !VERSION_US
    s32 y;

#endif
    func_8001A81C(&D_8009F9E4->unk28.unk0, &D_8009A228, &D_800A02E0);
#if !VERSION_US
    /* y less a 16th, as func_8001016C_eu and func_8001016C_de do */
    y = D_800A02E0.unk4;
    y *= 15;
    y /= 16;
    D_800A02E0.unk4 = y;
#endif
}

void func_80013CB8(s32 i, UnkStruct_8003A90C *part, s16 *values, s32 frame) {
    UnkStruct_8009AA38 m;
    u8 flags;
    UnkStruct_8009AA38 *out;
    UnkStruct_8009AA38 *parent;

    flags = part->unk7;
    func_80018DC0((flags & 4) ? part->unkE : values[frame + (u16) part->unkE],
                  (flags & 2) ? part->unk10 : values[frame + (u16) part->unk10],
                  (flags & 1) ? part->unk12 : values[frame + (u16) part->unk12], &m.unk0);
    m.unk24.unk0 = ((flags & 0x20) ? part->unk8 : values[frame + (u16) part->unk8]) << 4;
    m.unk24.unk4 = ((flags & 0x10) ? part->unkA : values[frame + (u16) part->unkA]) << 4;
    m.unk24.unk8 = ((flags & 8) ? part->unkC : values[frame + (u16) part->unkC]) << 4;
    out = &D_800A0300[i];
    parent = &D_800A0300[i - 1];
    func_80010820(&parent->unk0);
    func_8001006C(m.unk0.unk0, out->unk0.unk0, 4);
    out->unk24.unk0 += parent->unk24.unk0;
    out->unk24.unk4 += parent->unk24.unk4;
    out->unk24.unk8 += parent->unk24.unk8;
}

INCLUDE_ASM("asm/nonmatchings/4214", func_80013ECC);

s32 func_80013F08(UnkStruct_8003CF6C *inst) {
    SVECTOR p;
    SVECTOR *v;
    s32 frame;
    UnkStruct_8003CDAC *model;
    UnkStruct_8003A90C *part;
    UnkStruct_8001047C *screen;
    u8 *clip;
    UnkStruct_8003CE88 *verts;
    s32 i;

    model = inst->unk0;
    frame = 0;
    if (!((model->unkC.unk0 >> 25) & 1)) {
        frame = inst->unk48;
    }
    func_800178DC(&inst->unk4, D_800A0300);
    func_80010750(D_800A0300);
    func_800101D4(&inst->unk0->unk34->unk8[frame].unk0, &p, 1);
    if ((u8) func_80019E70(&p, inst->unk40) != 2) {
        return 0;
    }
    clip = D_8009F57C;
    screen = D_8009F578;
    if ((model->unkC.unk0 >> 25) & 1) {
        part = model->unk14;
        D_8009F570 = D_8009FAE0;
        v = model->unk1C->unk4[0]->unk4;
        D_800A02F0 = D_800A02E0;
        D_8009F574 = v;
        func_80013ECC(&D_800A02F0);
        for (;;) {
            i = part->unk0;
            func_80013CB8(i, part, model->unk18, inst->unk48);
            func_80010750(&D_800A0300[i]);
            LIGHT_NORMALS(&model->unk20->unk4[0]->unk4[part->unk1], &D_8009FAE0[part->unk1], part->unk2);
            func_8001047C(&model->unk1C->unk4[0]->unk4[part->unk3], &screen[part->unk3], &clip[part->unk3],
                          part->unk4);
            if (part->unk7 & 0x80) {
                break;
            }
            part++;
        }
    } else {
        func_8001AE14(&D_800A0300[0].unk0, &D_800A02E0, &D_800A02F0);
#if !VERSION_US
        D_800A02F0.unk4 -= D_800A02F0.unk4 / 16;
#endif
        func_80013ECC(&D_800A02F0);
        verts = model->unk1C->unk4[frame];
        D_8009F570 = model->unk20->unk4[frame]->unk4;
        D_8009F574 = v = verts->unk4;
        func_8001047C(v, screen, clip, verts->unk0);
    }
    return 1;
}

void func_80014164(UnkStruct_8003B144 *where, UnkStruct_8009AA38 *in, UnkStruct_8009AA38 *out,
                   UnkStruct_8009AA38 *view) {
    UnkStruct_8009AA38 m;
    UnkStruct_8009AA38 t;

    func_80018DC0(where->unkC, where->unkE, 0, &m.unk0);
    m.unk24.unk0 = where->unk0 << 4;
    m.unk24.unk4 = where->unk2 << 4;
    m.unk24.unk8 = where->unk4 << 4;
    func_80010820(&m.unk0);
    func_8001006C(in->unk0.unk0, t.unk0.unk0, 4);
    t.unk24.unk0 += m.unk24.unk0;
    t.unk24.unk4 += m.unk24.unk4;
    t.unk24.unk8 += m.unk24.unk8;
    func_80010820(&view->unk0);
    func_8001006C(t.unk0.unk0, out->unk0.unk0, 4);
    out->unk24.unk0 += view->unk24.unk0;
    out->unk24.unk4 += view->unk24.unk4;
    out->unk24.unk8 += view->unk24.unk8;
}

/* An instance whose parts each go somewhere else (2B10C's kind 4's pieces). */
void func_8001428C(UnkStruct_8003CF6C *inst, UnkStruct_8003B144 *where) {
    UnkStruct_8009AA38 m;
    UnkStruct_8009AA38 view;
    UnkStruct_8003CDAC *model;
    UnkStruct_8003A90C *part;
    UnkStruct_8001047C *screen;
    u8 *clip;
    s32 i;

    model = inst->unk0;
    func_800178DC(&inst->unk4, &view);
    clip = D_8009F57C;
    screen = D_8009F578;
    COPY_MATRIX((s32 *) &D_800A0300[0], (s32 *) &D_8009AA38);
    part = model->unk14;
    D_8009F570 = D_8009FAE0;
    D_8009F574 = model->unk1C->unk4[0]->unk4;
    D_800A02F0 = D_800A02E0;
    func_80013ECC(&D_800A02F0);
    for (;;) {
        i = part->unk0;
        func_80013CB8(i, part, model->unk18, inst->unk48);
        func_80014164(where, &D_800A0300[i], &m, &view);
        func_80010750(&m);
        LIGHT_NORMALS(&model->unk20->unk4[0]->unk4[part->unk1], &D_8009FAE0[part->unk1], part->unk2);
        func_8001047C(&model->unk1C->unk4[0]->unk4[part->unk3], &screen[part->unk3], &clip[part->unk3],
                      part->unk4);
        if (part->unk7 & 0x80) {
            break;
        }
        part++;
        where++;
    }
}

/* A star round a point: n triangles (at least as many as it is large, a
   multiple of four), each with its tip out by size (as far off as pos->vz)
   and its base through the point, narrower by angle's low byte (a shift);
   c2 at the tip, c1 at the base. angle >> 8 turns it. */
void func_80014490(SVECTOR *pos, u32 c1, u32 c2, s32 n, s32 size, s32 near, s32 angle) {
    s32 sin;
    s32 cos;
    UnkStruct_8009FA90 *p;
    UnkStruct_8009FA90 *q1;
    UnkStruct_8009FA90 *q2;
    UnkStruct_8009FA90 *q3;
    s32 z;
    s32 x;
    s32 y;
    s32 i;
    s32 base;
    s32 step;
    s32 hs;
    s32 hc;

    z = pos->vz;
    if (z - near <= 0) {
        return;
    }
    size = (size << 9) / z;
    x = pos->vx;
    y = pos->vy;
    p = NEW_PRIM();
    setlen(p, 1);
    p->tpage.code[0] = 0xE10006A0;
    setaddr(p, z - near);
    i = size * 4;
    if (i < 4) {
        i = 4;
    }
    n += ((i - n) >> 31) & (i - n);
    i = n - 1;
    c2 >>= 8;
    c2 |= 0x32000000;
    c1 >>= 8;
    do {
        TAKE_PRIM(p);
        SET_TAG_Z(p, 6, z - near);
        SET_COLOUR(&p->g3, c2);
        *(u32 *) &p->g3.r1 = *(u32 *) &p->g3.r2 = c1;
        i--;
    } while (i >= 0);
    p -= n - 1;
    q1 = p + n / 4;
    q2 = p + n / 2;
    q3 = p + n * 3 / 4;
    step = 0x20000 / n;
    base = angle >> 8;
    angle &= 0xFF;
    for (i = 1; i <= n / 4; i++) {
        func_8001846C(base + i * step / 32, &sin, &cos);
        cos = (cos * size) >> 16;
        sin = (sin * size) >> 16;
        hc = cos >> angle;
        hs = sin >> angle;
        p->g3.x0 = x + cos;
        p->g3.y0 = y + sin;
        p->g3.x1 = x - hs;
        p->g3.y1 = y + hc;
        p->g3.x2 = x + hs;
        p->g3.y2 = y - hc;
        p++;
        q1->g3.x0 = x - sin;
        q1->g3.y0 = y + cos;
        q1->g3.x1 = x + hc;
        q1->g3.y1 = y + hs;
        q1->g3.x2 = x - hc;
        q1->g3.y2 = y - hs;
        q1++;
        q2->g3.x0 = x - cos;
        q2->g3.y0 = y - sin;
        q2->g3.x1 = x + hs;
        q2->g3.y1 = y - hc;
        q2->g3.x2 = x - hs;
        q2->g3.y2 = y + hc;
        q2++;
        q3->g3.x0 = x + sin;
        q3->g3.y0 = y - cos;
        q3->g3.x1 = x - hc;
        q3->g3.y1 = y - hs;
        q3->g3.x2 = x + hc;
        q3->g3.y2 = y + hs;
        q3++;
    }
}

/* A disc of n triangles round a point: c1 in the middle, c2 at the edge.
   angle's low byte turns its corners by that many steps, too. */
void func_8001484C(SVECTOR *pos, u32 c1, u32 c2, s32 n, s32 size, s32 near, s32 angle) {
    s32 sin;
    s32 cos;
    s32 sin2;
    s32 cos2;
    UnkStruct_8009FA90 *p;
    UnkStruct_8009FA90 *q1;
    UnkStruct_8009FA90 *q2;
    UnkStruct_8009FA90 *q3;
    s32 z;
    s32 x;
    s32 y;
    s32 i;
    s32 base;
    s32 step;

    z = pos->vz;
    if (z - near <= 0) {
        return;
    }
    size = (size << 9) / z;
    x = pos->vx;
    y = pos->vy;
    TAKE_PRIM(p);
    setlen(p, 1);
    p->tpage.code[0] = 0xE10006A0;
    setaddr(p, z - near);
    i = size / 4 * 4;
    if (i < 4) {
        i = 4;
    }
    n += ((i - n) >> 31) & (i - n);
    i = n - 1;
    c1 >>= 8;
    c1 |= 0x32000000;
    c2 >>= 8;
    do {
        TAKE_PRIM(p);
        SET_TAG_Z(p, 6, z - near);
        p->g3.x0 = x;
        p->g3.y0 = y;
        SET_COLOUR(&p->g3, c1);
        *(u32 *) &p->g3.r1 = *(u32 *) &p->g3.r2 = c2;
        i--;
    } while (i >= 0);
    p -= n - 1;
    q1 = p + n / 4;
    q2 = p + n / 2;
    q3 = p + n * 3 / 4;
    base = angle >> 8;
    angle &= 0xFF;
    func_8001846C(base, &sin, &cos);
    cos = (cos * size) >> 16;
    sin = (sin * size) >> 16;
    step = 0x20000 / n;
    for (i = 1; i <= n / 4; i++) {
        func_8001846C(base + (i + angle) * step / 32, &sin2, &cos2);
        cos2 = (cos2 * size) >> 16;
        sin2 = (sin2 * size) >> 16;
        p->g3.x1 = x + cos;
        p->g3.y1 = y + sin;
        q1->g3.x1 = x - sin;
        q1->g3.y1 = y + cos;
        q2->g3.x1 = x - cos;
        q2->g3.y1 = y - sin;
        q3->g3.x1 = x + sin;
        q3->g3.y1 = y - cos;
        cos = cos2;
        sin = sin2;
        p->g3.x2 = x + cos2;
        p->g3.y2 = y + sin2;
        p++;
        q1->g3.x2 = x - sin2;
        q1->g3.y2 = y + cos2;
        q1++;
        q2->g3.x2 = x - cos2;
        q2->g3.y2 = y - sin2;
        q2++;
        q3->g3.x2 = x + sin2;
        q3->g3.y2 = y - cos2;
        q3++;
    }
}

/* About how long (dx, dy) is, into len (x and y the longer and the
   shorter of the two on the way). */
#define LENGTH(len, dx, dy, x, y, sum)                                 \
    x = dx;                                                            \
    if (x < 0) {                                                       \
        x = -x;                                                        \
    }                                                                  \
    y = dy;                                                            \
    if (y < 0) {                                                       \
        y = -y;                                                        \
    }                                                                  \
    if (x < y) {                                                       \
        x ^= y;                                                        \
        y ^= x;                                                        \
        x ^= y;                                                        \
    }                                                                  \
    if ((x >> 1) < y) {                                                \
        sum = x + y;                                                   \
        sum = (sum << 6) + (sum << 3) + (sum << 1) + x + (y << 5);     \
        y = x - y;                                                     \
        x = sum >> 7;                                                  \
    }                                                                  \
    len = x + (y >> 2) - (y >> 6)

#if VERSION_US
#define SCREEN_H 240
#else
#define SCREEN_H 256
#endif
/* Whether a four-cornered primitive is right of the screen or below it. */
#define OFF_SCREEN(p) \
    (((p)->x0 >= 320 || (p)->y0 >= SCREEN_H) && \
     ((p)->x1 >= 320 || (p)->y1 >= SCREEN_H) && \
     ((p)->x2 >= 320 || (p)->y2 >= SCREEN_H) && \
     ((p)->x3 >= 320 || (p)->y3 >= SCREEN_H))

/* A streak from one place to another (48F14's func_800596C4: a player's
   gun's beam), as wide at each end as def says. */
void func_80014C64(UnkStruct_80044610 *from, UnkStruct_80044610 *to, UnkStruct_80014C64 *def, s32 arg3) {
    SVECTOR pts[2];
    u8 clip[2];
    u8 uv[2];
    UnkStruct_8009F9F0 *q;
    s32 ra;
    s32 rb;
    s32 dx;
    s32 dy;
    s32 dx2;
    s32 dy2;
    s32 len;
    s32 x;
    s32 y;
    s32 sum;
    s32 za;
    s32 zb;
    s32 code;
    u32 colour;
    u32 colour2;
    u32 clut;
    u32 page;
    s16 depth;
    u8 fade;
    u8 tex;

    fade = (def->unk18 & 5) == 4;
    pts[0].vx = (from->unk0 - D_8009F9E4->unk58.unk24.unk0) >> 4;
    pts[0].vy = (from->unk4 - D_8009F9E4->unk58.unk24.unk4) >> 4;
    pts[0].vz = (from->unk8 - D_8009F9E4->unk58.unk24.unk8) >> 4;
    pts[1].vx = (to->unk0 - D_8009F9E4->unk58.unk24.unk0) >> 4;
    pts[1].vy = (to->unk4 - D_8009F9E4->unk58.unk24.unk4) >> 4;
    pts[1].vz = (to->unk8 - D_8009F9E4->unk58.unk24.unk8) >> 4;
    func_80010820(&D_8009F9E4->unk28.unk0);
    func_8001047C(pts, (UnkStruct_8001047C *) pts, clip, 2);
    if ((clip[0] | clip[1]) & 1) {
        return;
    }
    ra = def->unk8;
    za = pts[0].vz;
    ra = (ra << 9) / za;
    zb = pts[1].vz;
    rb = def->unkC;
    depth = ((za + zb) >> 1) - 200;
    dy = dy2 = pts[1].vy - pts[0].vy;
    dx = dx2 = pts[0].vx - pts[1].vx;
    rb = (rb << 9) / zb;
    LENGTH(len, dy, dx, x, y, sum);
    if (len > 0) {
        ra = (ra << 10) / len;
        rb = (rb << 10) / len;
        dy = (dy * ra) >> 10;
        dx = (dx * ra) >> 10;
        dy2 = (dy2 * rb) >> 10;
        dx2 = (dx2 * rb) >> 10;
    } else {
        dy = dy2 = dx = dx2 = 0;
    }
    colour = def->unk0;
    colour2 = def->unk4;
    if (def->unk18 & 1) {
        code = 0x2E;
        if (def->unk18 & 2) {
            code = 0x3E;
        }
    } else {
        code = 0x3A;
    }
    colour2 >>= 8;
    colour2 |= code << 24;
    colour >>= 8;
    colour |= code << 24;
    if ((def->unk18 & 3) == 2) {
        if (D_8009F9F0 >= D_8009FA28) {
            q = D_8009F9F0;
        } else {
            q = D_8009F9F0++;
        }
        setlen(q, 1);
        q->tpage.code[0] = 0xE10006A0;
        setaddr(q, depth);
    }
    if (D_8009F9F0 >= D_8009FA28) {
        q = D_8009F9F0;
    } else {
        q = D_8009F9F0++;
    }
    if (fade) {
        q->g4.x1 = pts[0].vx;
        q->g4.y1 = pts[0].vy;
        q->g4.x3 = pts[0].vx - dy;
        q->g4.y3 = pts[0].vy - dx;
        q->g4.x2 = pts[1].vx - dy2;
        q->g4.y2 = pts[1].vy - dx2;
        q->g4.x0 = pts[1].vx;
        q->g4.y0 = pts[1].vy;
        if (OFF_SCREEN(&q->g4)) {
            D_8009F9F0--;
        } else {
            setlen(q, 8);
            *(u32 *) &q->g4.r1 = colour;
            SET_COLOUR(&q->g4, colour2);
            *(u32 *) &q->g4.r2 = 0;
            *(u32 *) &q->g4.r3 = 0;
            setaddr(q, depth);
        }
    } else {
        if (def->unk18 & 1) {
            tex = def->unk14;
            clut = getClut((((u32) tex << 6) & 0x100) + 0x180, (tex & 3) + (((u32) tex << 5) | 0xFC)) << 16;
            if (def->unk18 & 2) {
                q->gt4.x1 = pts[0].vx + dy;
                q->gt4.y1 = pts[0].vy + dx;
                q->gt4.x3 = pts[0].vx - dy;
                q->gt4.y3 = pts[0].vy - dx;
                q->gt4.x2 = pts[1].vx - dy2;
                q->gt4.y2 = pts[1].vy - dx2;
                page = getTPage(1, 1, (((u32) tex >> 1) << 7) + 0x180, (tex & 1) << 8) << 16;
                q->gt4.x0 = pts[1].vx + dy;
                q->gt4.y0 = pts[1].vy + dx;
                if (OFF_SCREEN(&q->gt4)) {
                    D_8009F9F0--;
                    return;
                }
                setlen(q, 12);
                *(u32 *) &q->gt4.r1 = colour;
                SET_COLOUR(&q->gt4, colour2);
                *(u32 *) &q->gt4.r3 = colour;
                *(u32 *) &q->gt4.r2 = colour2;
                *(u16 *) uv = def->unk10.unk0[0] | (def->unk10.unk0[1] << 8);
                SET_UV(&q->gt4, 0, *(u16 *) uv | clut);
                *(u16 *) uv = def->unk10.unk0[2] | (def->unk10.unk0[1] << 8);
                *(u16 *) &q->gt4.u2 = *(u16 *) uv;
                *(u16 *) uv = def->unk10.unk0[2] | (def->unk10.unk0[3] << 8);
                *(u16 *) &q->gt4.u3 = *(u16 *) uv;
                *(u16 *) uv = def->unk10.unk0[0] | (def->unk10.unk0[3] << 8);
                SET_UV(&q->gt4, 1, *(u16 *) uv | page);
            } else {
                q->ft4.x1 = pts[0].vx + dy;
                q->ft4.y1 = pts[0].vy + dx;
                q->ft4.x3 = pts[0].vx - dy;
                q->ft4.y3 = pts[0].vy - dx;
                q->ft4.x2 = pts[1].vx - dy2;
                q->ft4.y2 = pts[1].vy - dx2;
                page = getTPage(1, 0, (((u32) tex >> 1) << 7) + 0x180, (tex & 1) << 8) << 16;
                q->ft4.x0 = pts[1].vx + dy;
                q->ft4.y0 = pts[1].vy + dx;
                if (OFF_SCREEN(&q->ft4)) {
                    D_8009F9F0--;
                    return;
                }
                setlen(q, 9);
                SET_COLOUR(&q->ft4, colour);
                *(u16 *) uv = def->unk10.unk0[0] | (def->unk10.unk0[1] << 8);
                SET_UV(&q->ft4, 0, *(u16 *) uv | clut);
                *(u16 *) uv = def->unk10.unk0[2] | (def->unk10.unk0[1] << 8);
                *(u16 *) &q->ft4.u2 = *(u16 *) uv;
                *(u16 *) uv = def->unk10.unk0[2] | (def->unk10.unk0[3] << 8);
                *(u16 *) &q->ft4.u3 = *(u16 *) uv;
                *(u16 *) uv = def->unk10.unk0[0] | (def->unk10.unk0[3] << 8);
                SET_UV(&q->ft4, 1, *(u16 *) uv | page);
            }
        } else {
            q->g4.x1 = pts[0].vx + dy;
            q->g4.y1 = pts[0].vy + dx;
            q->g4.x3 = pts[0].vx - dy;
            q->g4.y3 = pts[0].vy - dx;
            q->g4.x2 = pts[1].vx - dy2;
            q->g4.y2 = pts[1].vy - dx2;
            q->g4.x0 = pts[1].vx + dy;
            q->g4.y0 = pts[1].vy + dx;
            if (OFF_SCREEN(&q->g4)) {
                D_8009F9F0--;
                return;
            }
            setlen(q, 8);
            *(u32 *) &q->g4.r1 = colour;
            SET_COLOUR(&q->g4, colour2);
            *(u32 *) &q->g4.r3 = colour;
            *(u32 *) &q->g4.r2 = colour2;
        }
        /* fake: the loop gives depth its register */
        do {
            setaddr(q, depth);
        } while (0);
        return;
    }
again:
    if (D_8009F9F0 >= D_8009FA28) {
        q = D_8009F9F0;
    } else {
        q = D_8009F9F0++;
    }
    q->g4.x2 = pts[0].vx;
    q->g4.y2 = pts[0].vy;
    q->g4.x0 = pts[1].vx;
    q->g4.y0 = pts[1].vy;
    q->g4.x1 = pts[1].vx + dy2;
    q->g4.y1 = pts[1].vy + dx2;
    q->g4.x3 = pts[0].vx + dy;
    q->g4.y3 = pts[0].vy + dx;
    if (OFF_SCREEN(&q->g4)) {
        D_8009F9F0--;
        goto again;
    }
    setlen(q, 8);
    *(u32 *) &q->g4.r2 = colour;
    SET_COLOUR(&q->g4, colour2);
    *(u32 *) &q->g4.r3 = 0;
    *(u32 *) &q->g4.r1 = 0;
    setaddr(q, depth);
}

/* A line between two points, sizes wide at each (over its depth), as the
   four corners of a polygon: 0 when an end is off the screen. (The points
   on the screen are read as SVECTORs, x and y apart.) */
s32 func_80015830(UnkStruct_8003A9A0 *poly, UnkStruct_80015830 *ctx, UnkStruct_8001484C *sizes, s32 depth) {
    SVECTOR *a;
    SVECTOR *b;
    DVECTOR *out;
    s32 dx;
    s32 dy;
    s32 dx2;
    s32 dy2;
    s32 ra;
    s32 rb;
    s32 len;
    s32 x;
    s32 y;
    s32 sum;
    s32 za;
    s32 zb;

    a = (SVECTOR *) D_8009F578;
    if (!((D_8009F57C[poly->unk4[0]] | D_8009F57C[poly->unk4[1]]) & 1)) {
        b = a + poly->unk4[1];
        a += poly->unk4[0];
        ra = sizes->unk4[poly->unk4[2]];
        za = a->vz;
        ra = (ra << 9) / za;
        rb = sizes->unk4[poly->unk4[3]];
        zb = b->vz;
        ctx->unk10 = (za + zb) / 2;
        dx = b->vy - a->vy;
        dy = a->vx - b->vx;
        rb = (rb << 9) / zb;
        LENGTH(len, dx, dy, x, y, sum);
        if (len > 0) {
            ra = (ra << 10) / len;
            rb = (rb << 10) / len;
            dx2 = (dx * ra) >> 10;
            dy2 = (dy * ra) >> 10;
            dx = (dx * rb) >> 10;
            dy = (dy * rb) >> 10;
        } else {
            dx2 = dx = dy2 = dy = 0;
        }
        out = (DVECTOR *) ctx->unk0;
        out[0].vx = a->vx + dx2;
        out[0].vy = a->vy + dy2;
        out[1].vx = a->vx - dx2;
        out[1].vy = a->vy - dy2;
        out[2].vx = b->vx + dx;
        out[2].vy = b->vy + dy;
        out[3].vx = b->vx - dx;
        out[3].vy = b->vy - dy;
        return 1;
    }
    return 0;
}

/* Three points on the screen (each x | y << 16, as the GTE gives them):
   1 when they turn clockwise, else 0 and the three into out. */
s32 func_80015AF4(s32 a, s32 b, s32 c, s32 *out) {
    if (((s16) b - (s16) a) * ((c >> 16) - (a >> 16)) - ((s16) c - (s16) a) * ((b >> 16) - (a >> 16)) < 0) {
        return 1;
    }
    out[0] = a;
    out[1] = b;
    out[2] = c;
    return 0;
}

/* A polygon's corners on the screen into ctx, by its kind: a triangle and a
   quad (none of it off the screen, facing us), a square and a rectangle
   round a point, a line (func_80015830); a disc is drawn at once. 0 when
   there is nothing (more) to draw. */
s32 func_80015B68(UnkStruct_8003A9A0 *poly, UnkStruct_80015830 *ctx, UnkStruct_8001484C *sizes, s32 depth) {
    UnkStruct_8001047C *screen;
    DVECTOR *out;
    SVECTOR *p;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    u8 clip;
    s32 x;
    s32 y;
    s32 z;
    s32 w;
    s32 h;

    screen = D_8009F578;
    switch ((poly->unk0 >> 8) & 0xF) {
    case 3:
        a = poly->unk4[0];
        b = poly->unk4[1];
        c = poly->unk4[2];
        clip = D_8009F57C[a] | D_8009F57C[b] | D_8009F57C[c];
        if (clip & 1) {
            return 0;
        }
        if (clip != 0xC0) {
            return 0;
        }
        if (func_80015AF4(screen[a].unk0, screen[b].unk0, screen[c].unk0, ctx->unk0)) {
            return 0;
        }
        z = screen[a].unk4 + screen[b].unk4 + screen[c].unk4;
        z += screen[a].unk4 + z * 4;
        ctx->unk10 = (z >> 4) - depth;
        return 1;
    case 4:
        a = poly->unk4[0];
        b = poly->unk4[1];
        c = poly->unk4[2];
        d = poly->unk4[3];
        clip = D_8009F57C[a] | D_8009F57C[b] | D_8009F57C[c] | D_8009F57C[d];
        if (clip & 1) {
            return 0;
        }
        if (clip != 0xC0) {
            return 0;
        }
        if (func_80015AF4(screen[a].unk0, screen[b].unk0, screen[d].unk0, ctx->unk0)) {
            return 0;
        }
        ctx->unk0[3] = screen[c].unk0;
        ctx->unk10 = ((screen[a].unk4 + screen[b].unk4 + screen[c].unk4 + screen[d].unk4) >> 2) - depth;
        return 1;
    case 5:
    case 6:
        if (D_8009F57C[poly->unk4[0]] & 1) {
            return 0;
        }
        screen += poly->unk4[0];
        p = (SVECTOR *) screen; /* its x and y apart */
        z = p->vz;
        x = p->vx;
        y = p->vy;
        ctx->unk10 = z - depth;
        w = (sizes->unk4[poly->unk4[2]] << 9) / z;
        h = w;
        if (((poly->unk0 >> 8) & 0xF) == 6) {
            h = sizes->unk4[poly->unk4[3]];
            h = (h << 9) / z;
        }
        out = (DVECTOR *) ctx->unk0;
        out[0].vx = out[2].vx = x - w;
        out[1].vx = out[3].vx = x + w;
        out[0].vy = out[1].vy = y - h;
        out[3].vy = out[2].vy = y + h;
        return 1;
    case 7:
        return func_80015830(poly, ctx, sizes, depth);
    case 8:
        if (D_8009F57C[poly->unk4[0]] & 1) {
            return 0;
        }
        func_8001484C((SVECTOR *) &screen[poly->unk4[0]], *(u32 *) poly->unk4, *(u32 *) poly->unk8,
                      poly->unk0 >> 16, sizes->unk4[poly->unk8[0]], depth, 0);
        return 0;
    }
    return 0;
}

void func_80015F14(SVECTOR *n, CVECTOR *c, CVECTOR *out) {
    gte_ldv0(n);
    gte_ldrgb(c);
    gte_nccs();
    gte_strgb(out);
}

/* A polygon's primitive, by its kind (its low byte): bit 4 textured, bit
   5 a colour per corner, bit 6 four corners, bit 0 lit, bit 1
   semi-transparent. Its colours and texture are poly->unk0's high half in
   bytes into colours. */
void func_80015F38(UnkStruct_8003A9A0 *poly, UnkStruct_80015830 *ctx, UnkStruct_800172A8 *colours,
                   SVECTOR *normals) {
    u32 colour;
    UnkStruct_8009F9F0 *p;
    UnkStruct_800172A8 *tex;
    s32 last;
    u32 c;
    u32 page;
    u32 uv;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    u8 kind;

    kind = poly->unk0;
    tex = (UnkStruct_800172A8 *) ((u8 *) colours + (poly->unk0 >> 16));
    if (D_8009F9F0 >= D_8009FA28) {
        p = D_8009F9F0;
    } else {
        p = D_8009F9F0++;
    }
    colour = (kind & 2) << 24;
    setaddr(p, ctx->unk10);
    c = tex->unk0;
    c >>= 8;
    if (ctx->unk14) {
        colour |= (c & 0xFF) | ((c & 0xFCFC00) >> 1);
    } else {
        colour |= c;
    }
    xy0 = ctx->unk0[0];
    xy1 = ctx->unk0[1];
    xy2 = ctx->unk0[2];
    switch (kind >> 4) {
    case 0:
    case 4:
        SET_XY(&p->f4, 0, xy0);
        SET_XY(&p->f4, 1, xy1);
        SET_XY(&p->f4, 2, xy2);
        if (kind & 0x40) {
            SET_XY(&p->f4, 3, ctx->unk0[3]);
            setlen(p, 5);
            colour |= 0x28000000;
        } else {
            setlen(p, 4);
            colour |= 0x20000000;
        }
        if (kind & 1) {
            func_80015F14(&normals[poly->unk8[0]], (CVECTOR *) &colour, (CVECTOR *) &p->f4.r0);
        } else {
            SET_COLOUR(&p->f4, colour);
        }
        break;
    case 2:
    case 6:
        SET_XY(&p->g4, 0, xy0);
        SET_XY(&p->g4, 1, xy1);
        SET_XY(&p->g4, 2, xy2);
        if (kind & 0x40) {
            last = 3;
            SET_XY(&p->g4, 3, ctx->unk0[3]);
            setlen(p, 8);
            colour |= 0x38000000;
        } else {
            last = 2;
            setlen(p, 6);
            colour |= 0x30000000;
        }
        if (kind & 1) {
            func_80015F14(&normals[poly->unk8[0]], (CVECTOR *) &colour, (CVECTOR *) &p->g4.r0);
            func_80015F14(&normals[poly->unk8[1]], (CVECTOR *) &colour, (CVECTOR *) &p->g4.r1);
            func_80015F14(&normals[poly->unk8[last]], (CVECTOR *) &colour, (CVECTOR *) &p->g4.r2);
            if (last == 3) {
                func_80015F14(&normals[poly->unk8[2]], (CVECTOR *) &colour, (CVECTOR *) &p->g4.r3);
            }
        } else {
            *(u32 *) &p->g4.r0 = *(u32 *) &p->g4.r1 = *(u32 *) &p->g4.r2 = *(u32 *) &p->g4.r3 = colour;
        }
        break;
    case 1:
        SET_XY(&p->ft4, 0, xy0);
        SET_XY(&p->ft4, 1, xy1);
        SET_XY(&p->ft4, 2, xy2);
        setlen(p, 7);
        colour |= 0x24000000;
        if (kind & 1) {
            func_80015F14(&normals[poly->unk8[0]], (CVECTOR *) &colour, (CVECTOR *) &p->ft4.r0);
        } else {
            SET_COLOUR(&p->ft4, colour);
        }
        page = tex->unkC;
        uv = tex->unk4;
        SET_UV(&p->ft4, 0, ((uv & 0xFFFF) + ctx->unk16) | (page & 0xFFFF0000));
        SET_UV(&p->ft4, 1, ((uv >> 16) + ctx->unk16) | (page << 16));
        *(u16 *) &p->ft4.u2 = tex->unk8 + ctx->unk16;
        break;
    case 5:
        SET_XY(&p->ft4, 0, xy0);
        SET_XY(&p->ft4, 1, xy1);
        SET_XY(&p->ft4, 2, xy2);
        SET_XY(&p->ft4, 3, ctx->unk0[3]);
        setlen(p, 9);
        colour |= 0x2C000000;
        if (kind & 1) {
            func_80015F14(&normals[poly->unk8[0]], (CVECTOR *) &colour, (CVECTOR *) &p->ft4.r0);
        } else {
            SET_COLOUR(&p->ft4, colour);
        }
        page = tex->unkC;
        uv = tex->unk4;
        SET_UV(&p->ft4, 0, ((uv & 0xFFFF) + ctx->unk16) | (page & 0xFFFF0000));
        SET_UV(&p->ft4, 1, ((uv >> 16) + ctx->unk16) | (page << 16));
        uv = tex->unk8;
        *(u16 *) &p->ft4.u3 = ctx->unk16 + uv;
        *(u16 *) &p->ft4.u2 = ctx->unk16 + (uv >> 16);
        break;
    case 3:
        p->gt4w.unk8 = xy0;
        p->gt4w.unk14 = xy1;
        p->gt4w.unk20 = xy2;
        setlen(p, 9);
        colour |= 0x34000000;
        if (kind & 1) {
            func_80015F14(&normals[poly->unk8[0]], (CVECTOR *) &colour, (CVECTOR *) &p->gt4w.unk4);
            func_80015F14(&normals[poly->unk8[1]], (CVECTOR *) &colour, (CVECTOR *) &p->gt4w.unk10);
            func_80015F14(&normals[poly->unk8[2]], (CVECTOR *) &colour, (CVECTOR *) &p->gt4w.unk1C);
        } else {
            p->gt4w.unk4 = p->gt4w.unk10 = p->gt4w.unk1C = colour;
        }
        page = tex->unkC;
        uv = tex->unk4;
        p->gt4w.unkC = ((uv & 0xFFFF) + ctx->unk16) | (page & 0xFFFF0000);
        p->gt4w.unk18 = ((uv >> 16) + ctx->unk16) | (page << 16);
        p->gt4w.unk24 = tex->unk8 + ctx->unk16;
        break;
    case 7:
        p->gt4w.unk8 = xy0;
        p->gt4w.unk14 = xy1;
        p->gt4w.unk20 = xy2;
        p->gt4w.unk2C = ctx->unk0[3];
        setlen(p, 12);
        colour |= 0x3C000000;
        if (kind & 1) {
            func_80015F14(&normals[poly->unk8[0]], (CVECTOR *) &colour, (CVECTOR *) &p->gt4w.unk4);
            func_80015F14(&normals[poly->unk8[1]], (CVECTOR *) &colour, (CVECTOR *) &p->gt4w.unk10);
            func_80015F14(&normals[poly->unk8[3]], (CVECTOR *) &colour, (CVECTOR *) &p->gt4w.unk1C);
            func_80015F14(&normals[poly->unk8[2]], (CVECTOR *) &colour, (CVECTOR *) &p->gt4w.unk28);
        } else {
            p->gt4w.unk4 = p->gt4w.unk10 = p->gt4w.unk1C = p->gt4w.unk28 = colour;
        }
        page = tex->unkC;
        uv = tex->unk4;
        p->gt4w.unkC = ((uv & 0xFFFF) + ctx->unk16) | (page & 0xFFFF0000);
        p->gt4w.unk18 = ((uv >> 16) + ctx->unk16) | (page << 16);
        uv = tex->unk8;
        p->gt4w.unk30 = ctx->unk16 + uv;
        p->gt4w.unk24 = ctx->unk16 + (uv >> 16);
        break;
    }
}

/* A point between a and b, half as far again from (cx, cy) as the middle of
   the two is. */
#define BULGE(m, a, b)                                             \
    (m).vx = ((((a).vx + (b).vx - cx2) * 3) >> 2) + cx;            \
    (m).vy = ((((a).vy + (b).vy - cy2) * 3) >> 2) + cy;            \
    (m).vz = ((a).vz + (b).vz) >> 1

/* An instance's shadow on the ground under it, fainter the higher it is:
   an ellipse a quarter larger than its frame (its corners and a point
   between each two, eight triangles round the middle). */
void func_800164F4(UnkStruct_8003CF6C *inst) {
    SVECTOR pts[5];
    SVECTOR mids[5];
    UnkStruct_80044610 world[5];
    u8 clip[5];
    UnkStruct_8002AD58 *actor;
    UnkStruct_8002AD58 **on;
    UnkStruct_800175F8 *size;
    UnkStruct_80044610 *w;
    UnkStruct_8009F9F0 *q;
    SVECTOR *p;
    SVECTOR *m;
    SVECTOR *next;
    s32 ground;
    s32 shade;
    s32 middle;
    s32 edge;
    s32 rx;
    s32 rz;
    s32 x;
    s32 z;
    s32 i;
    s32 c;
    s32 cz;
    s32 sum;
    s32 cx;
    s32 cy;
    s32 cx2;
    s32 cy2;
    s16 height;

    on = NULL;
    if (inst->unk4A & 0x20) {
        on = &actor;
    }
    ground = func_80066F78(&inst->unk4.unk24, NULL, NULL, on);
    height = (inst->unk4.unk24.unk4 - ground) >> 4;
    if (height < -0x10) {
        return;
    }
    shade = 0x60 - (((height >> 1) * 3) >> 6);
    if (shade < 0) {
        return;
    }
    size = &inst->unk0->unk34->unk8[inst->unk48];
    rx = size->unk0.pad;
    rz = size->unkA;
    x = size->unk0.vx;
    z = size->unk0.vz;
    rx += rx / 4;
    rz += rz / 4;
    pts[0].vx = x - rx;
    pts[0].vy = 0;
    pts[0].vz = z;
    pts[1].vx = x;
    pts[1].vy = 0;
    pts[1].vz = z - rz;
    pts[2].vx = x + rx;
    pts[2].vy = 0;
    pts[2].vz = z;
    pts[3].vx = x;
    pts[3].vy = 0;
    pts[3].vz = z + rz;
    pts[4].vx = x;
    pts[4].vy = 0;
    pts[4].vz = z;
    func_80010750(&inst->unk4);
    func_80010234(pts, world, 5);
    w = world;
    for (i = 0; i < 5; i++) {
        pts[i].vx = (w->unk0 - D_8009F9E4->unk58.unk24.unk0) >> 4;
        pts[i].vy = (ground - D_8009F9E4->unk58.unk24.unk4) >> 4;
        pts[i].vz = (w->unk8 - D_8009F9E4->unk58.unk24.unk8) >> 4;
        w++;
    }
    func_80010820(&D_8009F9E4->unk28.unk0);
    if (func_8001047C(pts, (UnkStruct_8001047C *) pts, clip, 5) & 0x01C66000) {
        return;
    }
    c = clip[0] | clip[1] | clip[2] | clip[3];
    if (c & 1) {
        return;
    }
    if (c == 0xC0) {
        middle = shade | (shade << 8) | (shade << 16) | 0x36000000;
        shade >>= 8;
        edge = shade | (shade << 8) | (shade << 16) | 0xFF000000;
        cx = pts[4].vx;
        cy = pts[4].vy;
        cx2 = cx * 2;
        cy2 = cy * 2;
        BULGE(mids[0], pts[0], pts[1]);
        BULGE(mids[1], pts[1], pts[2]);
        BULGE(mids[2], pts[2], pts[3]);
        BULGE(mids[3], pts[3], pts[0]);
        p = pts;
        m = mids;
        for (i = 3; i >= 0; i--) {
            next = p + 1;
            if (i == 0) {
                next = p - 3;
            }
            if (D_8009F9F0 >= D_8009FA28) {
                q = D_8009F9F0;
            } else {
                q = D_8009F9F0++;
            }
            setlen(q, 9);
            cz = pts[4].vz;
            sum = cz + p->vz + m->vz;
            sum += cz + sum * 4;
            SET_COLOUR(&q->gt3, middle);
            *(u32 *) &q->gt3.r1 = *(u32 *) &q->gt3.r2 = edge;
            setaddr(q, (sum >> 4) - 0x200);
            SET_XY(&q->gt3, 0, *(s32 *) &pts[4]);
            SET_XY(&q->gt3, 1, *(s32 *) p);
            SET_XY(&q->gt3, 2, *(s32 *) m);
            SET_UV(&q->gt3, 0, 0);
            SET_UV(&q->gt3, 1, (D_8009FAA0 << 16) | 0x101);
            *(u16 *) &q->gt3.u2 = 1;
            if (D_8009F9F0 >= D_8009FA28) {
                q = D_8009F9F0;
            } else {
                q = D_8009F9F0++;
            }
            setlen(q, 9);
            cz = pts[4].vz;
            sum = cz + m->vz + next->vz;
            sum += cz + sum * 4;
            SET_COLOUR(&q->gt3, middle);
            *(u32 *) &q->gt3.r1 = *(u32 *) &q->gt3.r2 = edge;
            setaddr(q, (sum >> 4) - 0x200);
            SET_XY(&q->gt3, 0, *(s32 *) &pts[4]);
            SET_XY(&q->gt3, 1, *(s32 *) m);
            SET_XY(&q->gt3, 2, *(s32 *) next);
            SET_UV(&q->gt3, 0, 0);
            SET_UV(&q->gt3, 1, (D_8009FAA0 << 16) | 0x101);
            *(u16 *) &q->gt3.u2 = 1;
            m++;
            p++;
        }
    }
}

void func_80016A64(UnkStruct_8003CF6C *inst, s32 arg1, s32 groups) {
    UnkStruct_800188D0 rot;
    UnkStruct_80015830 ctx;
    UnkStruct_8003CDAC *model;
    UnkStruct_8001484C *sizes;
    UnkStruct_8003A9A0 *poly;
    UnkStruct_800172A8 *colours;
    SVECTOR *normals;
    SVECTOR *verts;
    s32 depth;
    s32 n;
    s32 group;
    u8 flags;

    verts = NULL;
    n = 0;
    ctx.unk16 = D_8009F580;
    model = inst->unk0;
    normals = D_8009F570;
    colours = model->unk28;
    poly = model->unk24->unk4;
    if (!((model->unkC.unk0 >> 25) & 1)) {
        n = inst->unk48;
    }
    flags = inst->unk4A;
    sizes = model->unk2C->unk4[n];
    depth = ((flags & 8) == 0) << 8;
    if (flags & 0x40) {
        verts = D_8009F574;
        func_80019470(&inst->unk4.unk0, &rot);
        func_80010820(&rot);
        AXIS(ctx.unk18, 0) = D_8009F9E4->unk0.unk0 - inst->unk4.unk24.unk0;
        AXIS(ctx.unk18, 1) = D_8009F9E4->unk0.unk4 - inst->unk4.unk24.unk4;
        AXIS(ctx.unk18, 2) = D_8009F9E4->unk0.unk8 - inst->unk4.unk24.unk8;
        func_8001006C(&ctx.unk18, &ctx.unk18, 1);
        func_80010820(&inst->unk4.unk0);
        ctx.unk24 = D_800A8EA4;
        ctx.unk15 = (model->unkC.unk0 >> 28) & 2;
        ctx.unk18.unk0 >>= 2;
        ctx.unk18.unk4 >>= 2;
        ctx.unk18.unk8 >>= 2;
    }
    ctx.unk14 = arg1;
    for (n = model->unk24->unk0; n > 0; n--) {
        group = 1 << ((poly->unk0 >> 12) & 7);
        if ((groups & group) && func_80015B68(poly, &ctx, sizes, depth) != 0) {
            if (((poly->unk0 >> 15) & 1)) {
                func_80016E6C(poly, &ctx, normals, verts);
            }
            func_80015F38(poly, &ctx, colours, normals);
        }
        poly++;
    }
}

/* A corner's texture coordinates from its normal n and where the eye is
   (16ths, in the model's space): the eye's direction (d) reflected about n
   (r), turned by the light matrix and brought to 0x1000 long, its x and z
   into uv[0] and uv[1] (an environment map). */
void func_80016C88(SVECTOR *v, SVECTOR *n, UnkStruct_80044610 *eye, u8 *uv) {
    SVECTOR d;
    SVECTOR r;
    SVECTOR t;
    s32 dot;
    s32 len;
    s32 k;
    s32 u;
    s32 w;

    d.vx = (eye->unk0 - (v->vx << 4)) >> 4;
    d.vy = (eye->unk4 - (v->vy << 4)) >> 4;
    d.vz = (eye->unk8 - (v->vz << 4)) >> 4;
    dot = (d.vx * n->vx + d.vy * n->vy + d.vz * n->vz) >> 12;
    r.vx = ((dot * n->vx) >> 11) - d.vx;
    r.vy = ((dot * n->vy) >> 11) - d.vy;
    r.vz = ((dot * n->vz) >> 11) - d.vz;
    func_8001010C(&r, &t, 1);
    w = 0x1000;
    u = 0x1000;
    len = (t.vx * t.vx + t.vy * t.vy + t.vz * t.vz) >> 12;
    if (len > 0) {
        k = func_80019904(len << 4) >> 4;
        u = ((t.vx * k) >> 12) + 0x1000;
        w = ((t.vz * k) >> 12) + 0x1000;
    }
    u = u < 0 ? 0 : u >= 0x1F80 ? 0x1F7F : u;
    w = w < 0 ? 0 : w >= 0x1F80 ? 0x1F7F : w;
    uv[0] = (u >> 6) + 1;
    uv[1] = (w >> 6) + 0x7D;
}

/* A reflecting polygon's reflection: a semi-transparent textured polygon
   over it, its texture coordinates from func_80016C88. */
void func_80016E6C(UnkStruct_8003A9A0 *poly, UnkStruct_80015830 *ctx, SVECTOR *normals, SVECTOR *verts) {
    UnkStruct_8009F9F0 *p;
    u32 tex;

    p = D_8009F9F0 < D_8009FA28 ? D_8009F9F0++ : D_8009F9F0;
    setaddr(&p->ft, ctx->unk10);
    tex = ctx->unk24;
    p->ft.unk8 = ctx->unk0[0];
    p->ft.unk10 = ctx->unk0[1];
    p->ft.unk18 = ctx->unk0[2];
    func_80016C88(&verts[poly->unk4[0]], &normals[poly->unk8[0]], &ctx->unk18, p->ft.unkC.unk0);
    func_80016C88(&verts[poly->unk4[1]], &normals[poly->unk8[1]], &ctx->unk18, p->ft.unk14.unk0);
    p->ft.unkE = tex >> 16;
    p->ft.unk16 = tex;
    switch (((poly->unk0 >> 8) & 0xF)) {
    case 3:
        p->ft.len = 7;
        p->ft.unk4 = (ctx->unk15 << 24) | 0x24808080;
        func_80016C88(&verts[poly->unk4[2]], &normals[poly->unk8[2]], &ctx->unk18, p->ft.unk1C.unk0);
        break;
    case 4:
        p->ft.unk20 = ctx->unk0[3];
        p->ft.len = 9;
        p->ft.unk4 = (ctx->unk15 << 24) | 0x2C808080;
        func_80016C88(&verts[poly->unk4[3]], &normals[poly->unk8[3]], &ctx->unk18, p->ft.unk1C.unk0);
        func_80016C88(&verts[poly->unk4[2]], &normals[poly->unk8[2]], &ctx->unk18, p->ft.unk24.unk0);
        break;
    }
}

void func_80017058(UnkStruct_8003CF6C *inst, u32 *mask, s32 groups) {
    UnkStruct_800188D0 rot;
    UnkStruct_80015830 ctx;
    UnkStruct_8003CDAC *model;
    UnkStruct_8001484C *sizes;
    UnkStruct_8003A9A0 *poly;
    UnkStruct_800172A8 *colours;
    SVECTOR *normals;
    SVECTOR *verts;
    s32 depth;
    s32 n;
    s32 group;
    u8 flags;

    verts = NULL;
    n = 0;
    ctx.unk16 = D_8009F580;
    model = inst->unk0;
    normals = D_8009F570;
    colours = model->unk28;
    poly = model->unk24->unk4;
    if (!((model->unkC.unk0 >> 25) & 1)) {
        n = inst->unk48;
    }
    flags = inst->unk4A;
    sizes = model->unk2C->unk4[n];
    depth = ((flags & 8) == 0) << 8;
    if (flags & 0x40) {
        verts = D_8009F574;
        func_80019470(&inst->unk4.unk0, &rot);
        func_80010820(&rot);
        AXIS(ctx.unk18, 0) = D_8009F9E4->unk0.unk0 - inst->unk4.unk24.unk0;
        AXIS(ctx.unk18, 1) = D_8009F9E4->unk0.unk4 - inst->unk4.unk24.unk4;
        AXIS(ctx.unk18, 2) = D_8009F9E4->unk0.unk8 - inst->unk4.unk24.unk8;
        func_8001006C(&ctx.unk18, &ctx.unk18, 1);
        func_80010820(&inst->unk4.unk0);
        ctx.unk24 = D_800A8EA4;
        ctx.unk15 = (model->unkC.unk0 >> 28) & 2;
        ctx.unk18.unk0 >>= 2;
        ctx.unk18.unk4 >>= 2;
        ctx.unk18.unk8 >>= 2;
    }
    ctx.unk14 = 0;
    for (n = model->unk24->unk0; n > 0; n--) {
        group = 1 << ((poly->unk0 >> 12) & 7);
        if ((groups & group) && (mask[n / 32] & (1 << (n & 31))) &&
            func_80015B68(poly, &ctx, sizes, depth) != 0) {
            if (((poly->unk0 >> 15) & 1)) {
                func_80016E6C(poly, &ctx, normals, verts);
            }
            func_80015F38(poly, &ctx, colours, normals);
        }
        poly++;
    }
}

/* As func_80015F38, but of four points and a normal of its own, always lit
   (its first argument is not used). */
s32 func_800172A8(s32 arg0, u8 kind, UnkStruct_800172A8 *tex, UnkStruct_800172A8_Points *at) {
    u32 colour[1]; /* (an array: its store stays before p's load) */
    UnkStruct_8009F9F0 *p;
    SVECTOR *normal;
    u32 page;
    u32 uv;
    u32 c;
    u32 clut;
    s32 xy0;
    s32 xy1;
    s32 xy2;

    clut = D_8009F580;
    normal = &at->unk20;
    if (D_8009F9F0 >= D_8009FA28) {
        p = D_8009F9F0;
    } else {
        p = D_8009F9F0++;
    }
    c = (kind & 2) << 24;
    colour[0] = c;
    setaddr(p, at->unk0[0].unk4);
    uv = tex->unk0;
    uv >>= 8;
    colour[0] = c | uv;
    xy0 = at->unk0[0].unk0;
    xy1 = at->unk0[1].unk0;
    xy2 = at->unk0[2].unk0;
    switch (kind >> 4) {
    case 0:
    case 2:
        SET_XY(&p->f4, 0, xy0);
        SET_XY(&p->f4, 1, xy1);
        SET_XY(&p->f4, 2, xy2);
        setlen(p, 4);
        colour[0] |= 0x20000000;
        func_80015F14(normal, (CVECTOR *) colour, (CVECTOR *) &p->f4.r0);
        break;
    case 1:
    case 3:
        SET_XY(&p->ft4, 0, xy0);
        SET_XY(&p->ft4, 1, xy1);
        SET_XY(&p->ft4, 2, xy2);
        setlen(p, 7);
        colour[0] |= 0x24000000;
        func_80015F14(normal, (CVECTOR *) colour, (CVECTOR *) &p->ft4.r0);
        uv = tex->unk4;
        page = tex->unkC;
        SET_UV(&p->ft4, 0, ((uv & 0xFFFF) + clut) | (page & 0xFFFF0000));
        SET_UV(&p->ft4, 1, ((uv >> 16) + clut) | (page << 16));
        *(u16 *) &p->ft4.u2 = tex->unk8 + clut;
        break;
    case 4:
    case 6:
        SET_XY(&p->f4, 0, xy0);
        SET_XY(&p->f4, 1, xy1);
        SET_XY(&p->f4, 3, xy2);
        SET_XY(&p->f4, 2, at->unk0[3].unk0);
        setlen(p, 5);
        colour[0] |= 0x28000000;
        func_80015F14(normal, (CVECTOR *) colour, (CVECTOR *) &p->f4.r0);
        break;
    case 5:
    case 7:
        SET_XY(&p->ft4, 0, xy0);
        SET_XY(&p->ft4, 1, xy1);
        SET_XY(&p->ft4, 3, xy2);
        SET_XY(&p->ft4, 2, at->unk0[3].unk0);
        setlen(p, 9);
        colour[0] |= 0x2C000000;
        func_80015F14(normal, (CVECTOR *) colour, (CVECTOR *) &p->ft4.r0);
        uv = tex->unk4;
        page = tex->unkC;
        SET_UV(&p->ft4, 0, ((uv & 0xFFFF) + clut) | (page & 0xFFFF0000));
        SET_UV(&p->ft4, 1, ((uv >> 16) + clut) | (page << 16));
        uv = tex->unk8;
        *(u16 *) &p->ft4.u3 = uv + clut;
        *(u16 *) &p->ft4.u2 = (uv >> 16) + clut;
        break;
    }
    return 1;
}

u8 func_80017508(UnkStruct_8003CF6C *inst, u32 *flags, s32 arg2) {
    u8 shown;

    if (inst->unk0 == NULL || (*flags & 0x20)) {
        return 0;
    }
    shown = func_80013F08(inst);
    if (shown) {
        func_80016A64(inst, (*flags >> 25) & 1, arg2);
    }
    return shown;
}

s32 func_800175A0(UnkStruct_8003CF6C *inst, s32 groups, UnkStruct_8003B144 *where, u32 *mask) {
    func_8001428C(inst, where);
    func_80017058(inst, mask, groups);
    return 1;
}

void func_800175F8(UnkStruct_8003CF6C *inst, s32 frame) {
    if (inst->unk48 == frame) {
        return;
    }
    inst->unk48 = frame;
    inst->unk40 = inst->unk0->unk34->unk8[frame].unkC << 4;
    inst->unk44 = inst->unk0->unk34->unk8[frame].unk8;
    inst->unk46 = inst->unk0->unk34->unk8[frame].unkE;
}

void func_80017668(UnkStruct_8003CF6C *inst, s32 i, UnkStruct_80044610 *out) {
    UnkStruct_8003CDAC *model;
    UnkStruct_8003CE88 *verts;
    SVECTOR *v;
    u8 j;

    model = inst->unk0;
    if ((model->unkC.unk0 >> 25) & 1) {
        verts = model->unk38;
        v = verts->unk4;
        v += inst->unk48 * verts->unk0;
        func_80010750(&inst->unk4);
        func_80010234(&v[i], out, 1);
    } else {
        j = model->unk30[i];
        func_80010750(&inst->unk4);
        func_80010234(&model->unk1C->unk4[inst->unk48]->unk4[j], out, 1);
    }
}

void func_8001774C(void) {
    D_8009F9E4 = NULL;
    D_8009F588 = NULL;
    D_8009F58C = 0;
}

void func_80017764(void) {
    UnkStruct_80017994 *node;
    UnkStruct_80017994 *next;

    next = D_8009F588;
    while (next != NULL) {
        node = next;
        next = next->unk8C;
        func_800181D4(node);
    }
    D_8009F588 = NULL;
}

void func_800177AC(UnkStruct_80044610 *pos) {
    UnkStruct_80044610 v;

    D_8009F9E4->unk0 = *pos;
    D_8009F9E4->unk58.unk24 = *pos;
    func_8001A81C(&D_8009F9E4->unk28.unk0, pos, &v);
    v.unk0 = -v.unk0;
    v.unk4 = -v.unk4;
    v.unk8 = -v.unk8;
    D_8009F9E4->unk28.unk24 = v;
}

void func_80017860(s32 rx, s32 ry, s32 rz) {
    func_800188D0(rx, ry, rz, &D_8009F9E4->unk58.unk0);
    func_80018860(&D_8009F9E4->unk58, &D_8009F9E4->unk28);
    D_8009F9E4->unk18 = rz;
    D_8009F9E4->unk1C = ry;
    D_8009F9E4->unk20 = rx;
}

void func_800178DC(UnkStruct_8009AA38 *m, UnkStruct_8009AA38 *out) {
    UnkStruct_80044610 saved;
    UnkStruct_80017994 *view;

    saved = m->unk24;
    view = D_8009F9E4;
    m->unk24.unk0 -= view->unk58.unk24.unk0;
    m->unk24.unk4 -= view->unk58.unk24.unk4;
    m->unk24.unk8 -= view->unk58.unk24.unk8;
    func_80010820(&view->unk28.unk0);
    /* the rotation's three rows and the translation */
    func_8001006C(m->unk0.unk0, out->unk0.unk0, 4);
    m->unk24 = saved;
}

s32 func_80017994(void) {
    UnkStruct_80017994 *node;
    UnkStruct_80017994 *tail;

    node = func_80017EBC(sizeof(UnkStruct_80017994), 2);
    COPY_MATRIX((s32 *) &node->unk28, (s32 *) &D_8009AA38);
    COPY_MATRIX((s32 *) &node->unk58, (s32 *) &D_8009AA38);
    node->unk88 = D_8009F58C++;
    node->unk8C = NULL;
    node->unk90 = NULL;
    tail = D_8009F588;
    if (tail != NULL) {
        while (tail->unk8C != NULL) {
            tail = tail->unk8C;
        }
        tail->unk8C = node;
        node->unk90 = tail;
    } else {
        D_8009F588 = node;
    }
    return node->unk88;
}

UnkStruct_80017994 *func_80017B28(s32 id) {
    UnkStruct_80017994 *node;

    for (node = D_8009F588; node != NULL; node = node->unk8C) {
        if (id == node->unk88) {
            return node;
        }
    }
    return NULL;
}

void func_80017B60(s32 id) {
    D_8009F9E4 = func_80017B28(id);
}

s32 func_80017B88(void) {
    return D_8009F594 >= D_8009F5A0;
}

void func_80017BA0(void) {
    if (D_8009FA9C != NULL) {
        func_8001E2C0(D_8009FA9C);
    }
    if (D_8009F590 != NULL) {
        func_8001E2C0(D_8009F590);
    }
    D_8009FA9C = NULL;
    D_8009F590 = NULL;
}

void func_80017BE8(void) {
    D_8009F59C = 0x203;
    D_8009FA9C = NULL;
    D_8009F590 = NULL;
    D_8009F5A0 = 0x182;
    D_8009F590 = func_8001E240(0x204 * sizeof(intptr_t), 3);
    D_8009F9E8 = HEAP_SIZE;
    for (D_8009FA9C = func_8001E240(D_8009F9E8, 3); D_8009FA9C == NULL; D_8009FA9C = func_8001E240(D_8009F9E8, 3)) {
        D_8009F9E8 -= 0x1000;
    }
}

void func_80017C68(s32 size0, s32 count0, s32 size1, s32 count1, s32 size2, s32 count2) {
    intptr_t *ranges;
    intptr_t base;
    s32 size;

    size = D_8009F9E8;
    ranges = D_8009F590;
    D_8009F594 = 3;
    base = (intptr_t) D_8009FA9C;
    D_8009F598 = 1;
    ranges[0] = base;
    ranges[1] = base;
    ranges[2] = base + size;
    ranges[3] = base + size;
    port_heap_give(D_8009FA9C, size);
    D_8009F9D0 = func_800194DC(count0, size0, 2);
    D_8009FA4C = func_800194DC(count2, size2, 2);
    D_8009FAAC = func_800194DC(count1, size1, 2);
}

void func_80017D20(void) {
    func_800181D4(D_8009FA4C);
    func_800181D4(D_8009FAAC);
    func_800181D4(D_8009F9D0);
}

s32 func_80017D5C(s32 size) {
    s32 i;
    intptr_t *range;

    range = &D_8009F590[D_8009F598];
    for (i = D_8009F598; i < D_8009F594; i += 2, range += 2) {
        if (range[1] - range[0] >= size) {
            return i;
        }
    }
    range = &D_8009F590[1];
    for (i = 1; i < D_8009F598; i += 2, range += 2) {
        if (range[1] - range[0] >= size) {
            return i;
        }
    }
    return -1;
}

s32 func_80017E0C(s32 size) {
    s32 i;
    intptr_t *range;

    range = &D_8009F590[D_8009F598 - 2];
    for (i = D_8009F598 - 2; i > 0; i -= 2, range -= 2) {
        if (range[1] - range[0] >= size) {
            return i;
        }
    }
    range = &D_8009F590[D_8009F594 - 2];
    for (i = D_8009F594 - 2; i >= D_8009F598; i -= 2, range -= 2) {
        if (range[1] - range[0] >= size) {
            return i;
        }
    }
    return -1;
}

/* A block's size with its header, before it is rounded. */
#ifdef TARGET_PC
#define ROOM(size) ((size) += BLOCK_ALIGN + sizeof(intptr_t) - 1 + PORT_HEAP_GUARD)
#else
#define ROOM(size) ((size) += BLOCK_ALIGN + sizeof(intptr_t) - 1)
#endif

void *func_80017EBC(s32 size, s32 kind) {
    intptr_t *block;
    s32 retry;
    s32 i;
    UnkStruct_800194DC *pool;

#ifdef TARGET_PC
    s32 wanted = size;
#endif

    if (size == 0) {
        return NULL;
    }
    block = NULL;
    retry = 1;
    for (;;) {
        switch (kind) {
            case 0:
                block = func_8001E240(size, 0);
                if (block != NULL || !retry) {
                    return block;
                }
                kind = 2;
                retry = 0;
                continue;
            case 2:
                ROOM(size);
                size &= ~(BLOCK_ALIGN - 1);
                i = func_80017D5C(size);
                if (i < 0) {
                    goto fail;
                }
                block = (intptr_t *) D_8009F590[i];
                D_8009F598 = i;
                port_heap_take(block, sizeof(intptr_t), sizeof(intptr_t));
                *block++ = size;
                port_heap_take(block, wanted, size - sizeof(intptr_t));
                if ((D_8009F590[i] += size) == D_8009F590[i + 1]) {
                    if (D_8009F594 >= 4) {
                        func_8001E318(D_8009F590 + i, D_8009F590 + i + 2, (D_8009F594 - i - 1) * sizeof(intptr_t));
                        D_8009F594 -= 2;
                    }
                }
                return block;
            case 1:
                ROOM(size);
                size &= ~(BLOCK_ALIGN - 1);
                i = func_80017E0C(size);
                if (i < 0) {
                fail:
                    size -= sizeof(intptr_t);
                    kind = 0;
                    retry = 0;
                    continue;
                }
                block = (intptr_t *) (D_8009F590[i + 1] -= size);
                port_heap_take(block, sizeof(intptr_t), sizeof(intptr_t));
                *block++ = size;
                port_heap_take(block, wanted, size - sizeof(intptr_t));
                if (D_8009F590[i] == D_8009F590[i + 1]) {
                    if (D_8009F594 >= 4) {
                        func_8001E318(D_8009F590 + i, D_8009F590 + i + 2, (D_8009F594 - i - 1) * sizeof(intptr_t));
                        D_8009F594 -= 2;
                        if (D_8009F598 >= i + 2) {
                            D_8009F598 -= 2;
                        }
                    }
                }
                return block;
            case 3:
                if (D_8009FA4C->unk0 >= size && D_8009FA4C->unkC > 0) {
                    pool = D_8009FA4C;
                } else if (D_8009FAAC->unk0 >= size && D_8009FAAC->unkC > 0) {
                    pool = D_8009FAAC;
#ifdef TARGET_PC
                } else if (D_8009F9D0->unk0 >= size && D_8009F9D0->unkC > 0) {
#else
                } else if (D_8009F9D0->unkC > 0) {
#endif
                    pool = D_8009F9D0;
                } else {
                    kind = 1;
                    continue;
                }
                block = func_800195A4(pool);
                break;
        }
        return block;
    }
}

s32 func_8001814C(intptr_t addr) {
    s32 lo;
    s32 hi;
    s32 mid;
    intptr_t *ranges;

    hi = D_8009F594 - 1;
    ranges = D_8009F590;
    lo = 0;
    while (hi - lo >= 2) {
        mid = (lo + hi) / 2;
        if (addr < ranges[mid]) {
            hi = mid;
        } else {
            lo = mid;
        }
    }
    if (addr >= ranges[hi]) {
        return hi;
    }
    return lo;
}

void func_800181D4(void *block) {
    intptr_t *start;
    intptr_t end;
    s32 i;
    intptr_t old;
    s32 count;

    if (((intptr_t) block >= (intptr_t) D_8009FA4C && (intptr_t) block < (intptr_t) D_8009FA4C->unk4)) {
        func_800195D0(D_8009FA4C, block);
    } else if (((intptr_t) block >= (intptr_t) D_8009F9D0 && (intptr_t) block < (intptr_t) D_8009F9D0->unk4)) {
        func_800195D0(D_8009F9D0, block);
    } else if (((intptr_t) block >= (intptr_t) D_8009FAAC && (intptr_t) block < (intptr_t) D_8009FAAC->unk4)) {
        func_800195D0(D_8009FAAC, block);
    } else if ((intptr_t) block >= D_8009F590[0] && (intptr_t) block < D_8009F590[D_8009F594]) {
        block = (intptr_t *) block - 1;
        start = block;
        i = func_8001814C((intptr_t) start);
        end = (intptr_t) start + *start;
        port_heap_give(start, end - (intptr_t) start);
        if ((intptr_t) start == D_8009F590[i]) {
            if (end == D_8009F590[i + 1]) {
                if (i != 0) {
                    if (i == D_8009F594 - 1) {
                        D_8009F590[i] = end;
                    } else {
                        func_8001E318(D_8009F590 + i, D_8009F590 + i + 2, (D_8009F594 - i - 1) * sizeof(intptr_t));
                        D_8009F594 -= 2;
                        if (D_8009F598 >= i) {
                            D_8009F598 -= 2;
                        }
                    }
                } else {
                    D_8009F590[1] = (intptr_t) start;
                }
            } else if (i > 0) {
                D_8009F590[i] = end;
            } else {
                func_8001E44C((u8 *) (D_8009F590 + 3), (u8 *) (D_8009F590 + 1), D_8009F594 * sizeof(intptr_t));
                D_8009F590[1] = (intptr_t) start;
                D_8009F590[2] = end;
                D_8009F594 += 2;
                D_8009F598 += 2;
            }
        } else if (end == D_8009F590[i + 1]) {
            count = D_8009F594;
            if (i + 1 < count) {
                D_8009F590[i + 1] = (intptr_t) start;
            } else {
                old = D_8009F590[count];
                D_8009F590[count] = (intptr_t) start;
                D_8009F590[count + 1] = end;
                D_8009F594 = count + 2;
                D_8009F590[count + 2] = old;
            }
        } else {
            func_8001E44C((u8 *) (D_8009F590 + i + 3), (u8 *) (D_8009F590 + i + 1), (D_8009F594 - i) * sizeof(intptr_t));
            D_8009F594 += 2;
            if (i < D_8009F598) {
                D_8009F598 += 2;
            }
            D_8009F590[i + 1] = (intptr_t) start;
            D_8009F590[i + 2] = end;
        }
    } else {
        func_8001E2C0(block);
    }
}

/* A block's size, its header's four bytes too: 51FD8 clears that many of
   the block's, so the original clears the next block's size as well (free,
   as it comes just after the allocation).  The port says the block's. */
s32 func_80018460(s32 *block) {
#ifdef TARGET_PC
    return ((intptr_t *) block)[-1] - sizeof(intptr_t) - PORT_HEAP_GUARD;
#else
    return block[-1];
#endif
}

void func_8001846C(s32 angle, s32 *arg1, s32 *arg2) {
    s32 i;
    s32 a;
    s32 b;

    angle &= 0xFFF;
    i = angle & 0x3FF;
    a = D_8009A234[i] << 1;
    b = D_8009A234[0x400 - i] << 1;
    switch (angle >> 10) {
        case 0:
            *arg1 = a;
            *arg2 = b;
            break;
        case 1:
            *arg1 = b;
            *arg2 = -a;
            break;
        case 2:
            *arg1 = -a;
            *arg2 = -b;
            break;
        case 3:
            *arg1 = -b;
            *arg2 = a;
            break;
    }
}

s32 func_80018534(s32 angle) {
    s32 i;
    s32 a;

    angle &= 0xFFF;
    i = angle & 0x3FF;
    if (angle & 0x400) {
        i = 0x400 - i;
    }
    a = D_8009A234[i] << 1;
    if (angle & 0x800) {
        a = -a;
    }
    return a;
}

s32 func_80018580(s32 x, s32 y) {
    u8 octant;
    s32 ax;
    s32 ay;

    if (x == 0 && y == 0) {
        return 0;
    }
    octant = (u32) x >> 31;
    ax = ((x >> 31) + x) ^ (x >> 31);
    ay = ((y >> 31) + y) ^ (y >> 31);
    if (y < 0) {
        octant = ((u32) x >> 31) | 2;
    }
    if (ax < ay) {
        octant |= 4;
    }
    switch (octant) {
        case 7:
            return -0x40 - ax * 32 / ay;
        case 6:
            return ax * 32 / ay - 0x40;
        case 5:
            return ax * 32 / ay + 0x40;
        case 4:
            return 0x40 - ax * 32 / ay;
        case 3:
            return ay * 32 / ax - 0x80;
        case 2:
            return -(ay * 32 / ax);
        case 1:
            return 0x80 - ay * 32 / ax;
        case 0:
            return ay * 32 / ax;
    }
    return 0;
}

u32 func_800187C8(u32 value) {
    u32 root;
    u32 rem;
    u32 trial;
    s32 i;

    root = 0;
    rem = root;
    i = 23;
    do {
        rem = (rem << 2) | (value >> 30);
        root <<= 1;
        trial = (root << 1) + 1;
        value <<= 2;
        if (rem >= trial) {
            rem -= trial;
            root++;
        }
    } while (--i != -1);
    return root;
}

u32 func_80018818(u32 divisor) {
    u32 rem;
    u32 quot;
    u32 carry;
    s32 i;

    rem = 2;
    quot = 0;
    carry = quot;
    for (i = 32; i > 0; i--) {
        quot <<= 1;
        if (carry != 0 || divisor < rem) {
            rem -= divisor;
            quot |= 1;
        }
        carry = rem & 0x80000000;
        rem <<= 1;
    }
    return quot;
}

void func_80018860(UnkStruct_8009AA38 *m, UnkStruct_8009AA38 *out) {
    UnkStruct_80044610 *t;

    func_80019470(&m->unk0, &out->unk0);
    t = &out->unk24;
    func_8001A81C(&out->unk0, &m->unk24, t);
    t->unk0 = -t->unk0;
    t->unk4 = -t->unk4;
    t->unk8 = -t->unk8;
}

/* A matrix's row r's word c, through an array of s32[3]: the first of each
   row then isn't a field to the compiler, and a store to it may change
   what the locals' addresses point at (func_800188D0's sines are read again
   after it). */
#define ELT(m, r, c) (((s32 (*)[3]) (m))[r][c])

void func_800188D0(s32 rx, s32 ry, s32 rz, UnkStruct_800188D0 *m) {
    s32 sy;
    s32 cy;
    s32 sx;
    s32 cx;
    s32 sz;
    s32 cz;
    s32 sxsy;
    s32 sxcy;

    rz &= 0xFFF;
    ry &= 0xFFF;
    rx &= 0xFFF;

    if (rz == 0) {
        if (ry == 0) {
            ELT(m, 1, 1) = 0x10000;
            ELT(m, 0, 1) = ELT(m, 1, 0) = ELT(m, 1, 2) = ELT(m, 2, 1) = 0;
            if (rx != 0) {
                func_8001846C(rx, &sy, &cy);
                ELT(m, 2, 2) = ELT(m, 0, 0) = cy;
                ELT(m, 2, 0) = sy;
                ELT(m, 0, 2) = -sy;
            } else {
                ELT(m, 0, 0) = ELT(m, 2, 2) = 0x10000;
                ELT(m, 0, 2) = ELT(m, 2, 0) = 0;
            }
        } else {
            func_8001846C(ry, &sx, &cx);
            if (rx == 0) {
                ELT(m, 0, 0) = 0x10000;
                ELT(m, 0, 1) = ELT(m, 0, 2) = ELT(m, 1, 0) = ELT(m, 2, 0) = 0;
                ELT(m, 1, 1) = ELT(m, 2, 2) = cx;
                ELT(m, 1, 2) = sx;
                ELT(m, 2, 1) = -sx;
            } else {
                func_8001846C(rx, &sy, &cy);
                ELT(m, 0, 0) = cy;
                ELT(m, 0, 1) = 0;
                ELT(m, 0, 2) = -sy;
                ELT(m, 1, 1) = cx;
                ELT(m, 2, 1) = -sx;
                sx >>= 2;
                cx >>= 2;
                sy >>= 2;
                cy >>= 2;
                ELT(m, 1, 0) = (sx * sy) >> 12;
                ELT(m, 1, 2) = (sx * cy) >> 12;
                ELT(m, 2, 0) = (cx * sy) >> 12;
                ELT(m, 2, 2) = (cx * cy) >> 12;
            }
        }
    } else {
        func_8001846C(rz, &sz, &cz);
        if (ry == 0) {
            if (rx == 0) {
ELT(m, 2, 0) = 0;
                ELT(m, 1, 1) = ELT(m, 0, 0) = cz;
                ELT(m, 2, 2) = 0x10000;
                ELT(m, 0, 2) = ELT(m, 1, 2) = ELT(m, 2, 1) = 0;
                ELT(m, 0, 1) = sz;
                ELT(m, 1, 0) = -sz;
                           } else {
                func_8001846C(rx, &sy, &cy);
                ELT(m, 2, 0) = sy;
                ELT(m, 2, 1) = 0;
                ELT(m, 2, 2) = cy;
                ELT(m, 0, 1) = sz;
                ELT(m, 1, 1) = cz;
                sz >>= 2;
                cz >>= 2;
                sy >>= 2;
                cy >>= 2;
                ELT(m, 0, 0) = (cz * cy) >> 12;
                ELT(m, 0, 2) = -(cz * sy) >> 12;
                ELT(m, 1, 0) = -(sz * cy) >> 12;
                ELT(m, 1, 2) = (sz * sy) >> 12;
            }
        } else {
            func_8001846C(ry, &sx, &cx);
            if (rx == 0) {
                ELT(m, 2, 0) = 0;
                ELT(m, 2, 1) = -sx;
                ELT(m, 2, 2) = cx;
                ELT(m, 0, 0) = cz;
                ELT(m, 1, 0) = -sz;
                sz >>= 2;
                cz >>= 2;
                sx >>= 2;
                cx >>= 2;
                ELT(m, 0, 1) = (sz * cx) >> 12;
                ELT(m, 0, 2) = (sz * sx) >> 12;
                ELT(m, 1, 1) = (cz * cx) >> 12;
                ELT(m, 1, 2) = (cz * sx) >> 12;
            } else {
                func_8001846C(rx, &sy, &cy);
                ELT(m, 2, 1) = -sx;
                sz >>= 2;
                cz >>= 2;
                sx >>= 2;
                cx >>= 2;
                sy >>= 2;
                cy >>= 2;
                sxsy = (sz * sx) >> 14;
                ELT(m, 0, 0) = (cz * cy + sxsy * sy) >> 12;
                ELT(m, 0, 1) = (sz * cx) >> 12;
                ELT(m, 0, 2) = (sxsy * cy - cz * sy) >> 12;
                sxcy = (sx * cz) >> 14;
                ELT(m, 1, 0) = (sxcy * sy - sz * cy) >> 12;
                ELT(m, 1, 1) = (cz * cx) >> 12;
                ELT(m, 1, 2) = (sz * sy + sxcy * cy) >> 12;
                ELT(m, 2, 0) = (cx * sy) >> 12;
                ELT(m, 2, 2) = (cx * cy) >> 12;
            }
        }
    }
}

void func_80018DC0(s32 rx, s32 ry, s32 rz, UnkStruct_800188D0 *m) {
    s32 sy;
    s32 cy;
    s32 sx;
    s32 cx;
    s32 sz;
    s32 cz;
    s32 sxsy;
    s32 sycx;

    rz &= 0xFFF;
    ry &= 0xFFF;
    rx &= 0xFFF;

    if (rz == 0) {
        if (ry == 0) {
            ELT(m, 1, 1) = 0x10000;
            ELT(m, 0, 1) = ELT(m, 1, 0) = ELT(m, 1, 2) = ELT(m, 2, 1) = 0;
            if (rx != 0) {
                func_8001846C(rx, &sy, &cy);
                ELT(m, 2, 2) = ELT(m, 0, 0) = cy;
                ELT(m, 2, 0) = sy;
                ELT(m, 0, 2) = -sy;
            } else {
                ELT(m, 0, 0) = ELT(m, 2, 2) = 0x10000;
                ELT(m, 0, 2) = ELT(m, 2, 0) = 0;
            }
        } else {
            func_8001846C(ry, &sx, &cx);
            if (rx == 0) {
                ELT(m, 0, 0) = 0x10000;
                ELT(m, 0, 1) = ELT(m, 0, 2) = ELT(m, 1, 0) = ELT(m, 2, 0) = 0;
                ELT(m, 1, 1) = ELT(m, 2, 2) = cx;
                ELT(m, 1, 2) = sx;
                ELT(m, 2, 1) = -sx;
            } else {
                func_8001846C(rx, &sy, &cy);
                ELT(m, 0, 0) = cy;
                ELT(m, 0, 1) = 0;
                ELT(m, 0, 2) = -sy;
                ELT(m, 1, 1) = cx;
                ELT(m, 2, 1) = -sx;
                sx >>= 2;
                cx >>= 2;
                sy >>= 2;
                cy >>= 2;
                ELT(m, 1, 0) = (sx * sy) >> 12;
                ELT(m, 1, 2) = (sx * cy) >> 12;
                ELT(m, 2, 0) = (cx * sy) >> 12;
                ELT(m, 2, 2) = (cx * cy) >> 12;
            }
        }
    } else {
        func_8001846C(rz, &sz, &cz);
        if (ry == 0) {
            if (rx == 0) {
ELT(m, 2, 0) = 0;
                ELT(m, 1, 1) = ELT(m, 0, 0) = cz;
                ELT(m, 2, 2) = 0x10000;
                ELT(m, 0, 2) = ELT(m, 1, 2) = ELT(m, 2, 1) = 0;
                ELT(m, 0, 1) = sz;
                ELT(m, 1, 0) = -sz;
                           } else {
                func_8001846C(rx, &sy, &cy);
                ELT(m, 1, 0) = -sz;
                ELT(m, 1, 1) = cz;
                ELT(m, 1, 2) = 0;
                ELT(m, 0, 2) = -sy;
                ELT(m, 2, 2) = cy;
                sz >>= 2;
                cz >>= 2;
                sy >>= 2;
                cy >>= 2;
                ELT(m, 0, 0) = (cz * cy) >> 12;
                ELT(m, 0, 1) = (cy * sz) >> 12;
                ELT(m, 2, 0) = (cz * sy) >> 12;
                ELT(m, 2, 1) = (sz * sy) >> 12;
            }
        } else {
            func_8001846C(ry, &sx, &cx);
            if (rx == 0) {
                ELT(m, 0, 0) = cz;
                ELT(m, 0, 1) = sz;
                ELT(m, 0, 2) = 0;
                ELT(m, 1, 2) = sx;
                ELT(m, 2, 2) = cx;
                sz >>= 2;
                cz >>= 2;
                sx >>= 2;
                cx >>= 2;
                ELT(m, 1, 0) = -(cx * sz) >> 12;
                ELT(m, 1, 1) = (cx * cz) >> 12;
                ELT(m, 2, 0) = (sx * sz) >> 12;
                ELT(m, 2, 1) = -(cz * sx) >> 12;
            } else {
                func_8001846C(rx, &sy, &cy);
                ELT(m, 0, 2) = -sy;
                sz >>= 2;
                cz >>= 2;
                sx >>= 2;
                cx >>= 2;
                sy >>= 2;
                cy >>= 2;
                ELT(m, 0, 0) = (cz * cy) >> 12;
                ELT(m, 0, 1) = (cy * sz) >> 12;
                sxsy = (sx * sy) >> 14;
                ELT(m, 1, 0) = (cz * sxsy - cx * sz) >> 12;
                ELT(m, 1, 1) = (cx * cz + sz * sxsy) >> 12;
                ELT(m, 1, 2) = (cy * sx) >> 12;
                sycx = (cx * sy) >> 14;
                ELT(m, 2, 0) = (sx * sz + sycx * cz) >> 12;
                ELT(m, 2, 1) = (sycx * sz - cz * sx) >> 12;
                ELT(m, 2, 2) = (cx * cy) >> 12;
            }
        }
    }
}

void func_800192AC(UnkStruct_80044610 *a, UnkStruct_80044610 *b, UnkStruct_800188D0 *m) {
    func_80010974(a, b, &m->unk0[0]);
    func_8001A180(&m->unk0[0]);
    func_80010974(&m->unk0[0], a, &m->unk0[2]);
    m->unk0[1] = *a;
}

void func_80019310(UnkStruct_80044610 *a, UnkStruct_80044610 *b, UnkStruct_800188D0 *m) {
    func_80010974(b, a, &m->unk0[0]);
    func_8001A180(&m->unk0[0]);
    func_80010974(a, &m->unk0[0], &m->unk0[1]);
    m->unk0[2] = *a;
}

void func_8001937C(UnkStruct_80044610 *a, UnkStruct_800188D0 *m) {
    m->unk0[0].unk0 = 0;
    m->unk0[0].unk4 = -a->unk8;
    m->unk0[0].unk8 = a->unk0;
    func_8001A180(&m->unk0[0]);
    func_80010974(a, &m->unk0[0], &m->unk0[1]);
    m->unk0[2] = *a;
}

void func_800193F8(UnkStruct_80044610 *a, UnkStruct_800188D0 *m) {
    m->unk0[0].unk0 = a->unk8;
    m->unk0[0].unk4 = 0;
    m->unk0[0].unk8 = -a->unk0;
    func_8001A180(&m->unk0[0]);
    func_80010974(a, &m->unk0[0], &m->unk0[1]);
    m->unk0[2] = *a;
}

void func_80019470(UnkStruct_800188D0 *m, UnkStruct_800188D0 *out) {
    out->unk0[0].unk0 = m->unk0[0].unk0;
    out->unk0[0].unk4 = m->unk0[1].unk0;
    out->unk0[0].unk8 = m->unk0[2].unk0;
    out->unk0[1].unk0 = m->unk0[0].unk4;
    out->unk0[1].unk4 = m->unk0[1].unk4;
    out->unk0[1].unk8 = m->unk0[2].unk4;
    out->unk0[2].unk0 = m->unk0[0].unk8;
    out->unk0[2].unk4 = m->unk0[1].unk8;
    out->unk0[2].unk8 = m->unk0[2].unk8;
}

UnkStruct_800194DC *func_800194DC(s32 count, s32 size, s32 arg2) {
    UnkStruct_800194DC *pool;
    void **block;
    void *prev;
    s32 total;

    size = (size + BLOCK_ALIGN - 1) & ~(BLOCK_ALIGN - 1);
    total = count * size + sizeof(UnkStruct_800194DC);
    pool = func_80017EBC(total, arg2);
    if (pool != NULL) {
        prev = NULL;
        block = (void **) (pool + 1);
        pool->unk8 = count;
        pool->unkC = count;
        pool->unk0 = size;
        pool->unk4 = (u8 *) (total + (uintptr_t) pool);
        while (count-- > 0) {
            *block = prev;
            prev = block;
            block = (void **) ((u8 *) prev + size);
        }
        pool->unk10 = prev;
    }
    return pool;
}

void func_80019584(UnkStruct_800194DC *pool) {
    func_800181D4(pool);
}

void *func_800195A4(UnkStruct_800194DC *pool) {
    void **block;

    block = pool->unk10;
    if (block != NULL) {
        pool->unk10 = *block;
        pool->unkC--;
        port_heap_take(block, pool->unk0, pool->unk0);
    }
    return block;
}

void func_800195D0(UnkStruct_800194DC *pool, void *block) {
    if (block != pool) { /* (func_80017D20 gives back the pools themselves) */
        port_heap_give(block, pool->unk0);
        port_heap_take(block, sizeof(void *), sizeof(void *));
    }
    *(void **) block = pool->unk10;
    pool->unk10 = block;
    pool->unkC++;
}

s32 func_800195F0(u32 value) {
    s32 count;

    count = 32;
    if ((value << 16) != 0) {
        value <<= 16;
        count = 16;
    }
    if ((value << 8) != 0) {
        value <<= 8;
        count -= 8;
    }
    if ((value << 4) != 0) {
        value <<= 4;
        count -= 4;
    }
    if ((value << 2) != 0) {
        value <<= 2;
        count -= 2;
    }
    if ((value << 1) != 0) {
        value <<= 1;
        count -= 1;
    }
    if (value != 0) {
        count -= 1;
    }
    return count;
}

s32 func_80019668(void) {
    s32 i;
    s32 j;

    i = D_8009F5A8 - 1;
    j = D_8009F5A8 + 2;
    if (i < 0) {
        i = 19;
    } else if (j >= 20) {
        j = D_8009F5A8 - 18;
    }
    D_8009F5A8 = i;
    return D_800A0480[i] += D_800A0480[j];
}

s32 func_800196C4(void) {
    s32 i;
    s32 j;

    i = D_8009F5AC - 1;
    j = D_8009F5AC + 2;
    if (i < 0) {
        i = 19;
    } else if (j >= 20) {
        j = D_8009F5AC - 18;
    }
    D_8009F5AC = i;
    return D_800A04D0[i] += D_800A04D0[j];
}

s32 func_80019720(void) {
    u32 hi;
    u32 lo;

    hi = ((u32) D_8009F214 >> 16) * 16807;
    lo = (D_8009F214 & 0xFFFF) * 16807;
    D_8009F214 = lo + ((hi & 0x7FFF) << 16) + (hi >> 15);
    if (D_8009F214 < 0) {
        D_8009F214 -= 0x7FFFFFFF;
    }
    return D_8009F214;
}

void func_800197A8(s32 seed) {
    s32 i;

    D_8009F214 = seed;
    D_8009F5A8 = 20;
    D_8009F5AC = 20;
    for (i = 0; i < 20; i++) {
        D_800A0480[i] = func_80019720();
    }
    for (i = 0; i < 20; i++) {
        D_800A04D0[i] = func_80019720();
    }
}

void func_80019828(void) {
    s32 i;
    s32 j;
    u32 x;
    s32 shift;

    D_8009F5B0 = func_80017EBC(0x400 * sizeof(u16), 2);
    for (i = 0, j = 0; j < 0x400; i++, j++) {
        x = func_800187C8(func_80018818(i));
        shift = 21;
        if (x != 0) {
            shift -= Lzc(x);
        }
        if (shift > 0) {
            x >>= shift;
        }
        x <<= 5;
        x |= shift;
        D_8009F5B0[j] = x;
    }
    func_800197A8(0x457);
}

void func_800198DC(void) {
    if (D_8009F5B0 != NULL) {
        func_800181D4(D_8009F5B0);
    }
}
