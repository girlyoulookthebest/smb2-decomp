/**
 * avload.c (main.dol)
 *
 * GMA model / TPL texture file loading and GX texture object setup. File access and memory go
 * through function pointers set up by avsystem.c (DVD + OS heap by default).
 */

#include "types.h"

typedef struct
{
    u32 dummy[8];
} GXTexObj;

typedef struct
{
    u8 dummy[0x40];
} DVDFileInfo;

/* Pointer fields of the disc/heap-image structs are DPTR (4-byte on the x64
 * PC build, docs/x64.md; empty on GC). */

struct TPLTextureHeader
{
    /*0x00*/ u32 format;
    /*0x04*/ u32 imageOffset;
    /*0x08*/ u16 width;
    /*0x0A*/ u16 height;
    /*0x0C*/ u16 maxLod;
    /*0x0E*/ u16 unkE;
};

struct TPL
{
    /*0x00*/ int numTextures;
    /*0x04*/ struct TPLTextureHeader * DPTR texHeaders;
    /*0x08*/ u8 * DPTR fileData;
    /*0x0C*/ u32 flags;
};

struct GMATevLayer
{
    /*0x00*/ u32 flags;
    /*0x04*/ u16 texIndex;
    /*0x06*/ s8 lodBias;
    /*0x07*/ u8 maxAniso;
    /*0x08*/ GXTexObj * DPTR texObj;
    /*0x0C*/ u8 fillerC[0x14 - 0xC];
    /*0x14*/ void * DPTR imagePtr;
};

struct GMAModel
{
    /*0x00*/ u8 filler0[0x24];
    /*0x24*/ GXTexObj * DPTR texObjs;
};

struct GMAModelEntry
{
    struct GMAModel * DPTR model;
    char * DPTR name;
};

struct GMA
{
    /*0x00*/ int numModels;
    /*0x04*/ u8 * DPTR modelsBase;
    /*0x08*/ struct GMAModelEntry * DPTR modelEntries;
    /*0x0C*/ char * DPTR namesBase;
    /*0x10*/ u32 flags;
};

extern DVDFileInfo *(*g_get_some_dvd_info_func_ptr)(void);
extern int (*g_some_dvd_open_func_ptr)(char *name, DVDFileInfo *info);
extern u32 (*g_get_dvd_file_size_func_ptr)(DVDFileInfo *info);
extern void *(*os_alloc_from_heap_func_ptr)(u32 size);
extern void (*os_free_to_heap_func_ptr)(void *ptr);
extern int (*g_read_file_with_dvd_prio2_func_ptr)(DVDFileInfo *info, void *buf, u32 size, u32 offset);
extern int (*g_some_dvd_close_func_ptr)(DVDFileInfo *info);
extern void (*g_some_empty_function_func_ptr)(DVDFileInfo *info);
extern int currentHeap;

void OSReport(const char *fmt, ...);
void OSPanic(const char *file, int line, const char *msg, ...);
int sprintf(char *buf, const char *fmt, ...);
void *OSAllocFromHeap(int heap, u32 size);
void OSFreeToHeap(int heap, void *ptr);
int DVDOpen(char *fileName, DVDFileInfo *info);
int DVDReadPrio(DVDFileInfo *info, void *addr, int length, int offset, int prio);
int DVDClose(DVDFileInfo *info);
void GXInitTexObj(GXTexObj *obj, void *image, u16 width, u16 height, int format, int wrapS, int wrapT,
                  u8 mipmap);
void GXInitTexObjLOD(GXTexObj *obj, int minFilt, int magFilt, float minLod, float maxLod, float lodBias,
                     u8 biasClamp, u8 edgeLod, int maxAniso);

GXTexObj *g_init_gma_model_materials(struct GMAModel *model, struct TPL *tpl, GXTexObj *texObjs);
void g_init_gma(struct GMA *gma, void *data, struct TPL *tpl);
void g_panic_in_avload(char *fmt, char *name);

#ifndef __MWERKS__
/* PC port: GMA/TPL files are big-endian on disc; the headers are swapped right
 * after the read (pc_port endian_gma.c / endian_fix.c). */
void pc_swap_gma(void *gmaFileData);
void pc_swap_gma_model(void *modelData);
void pc_swap_tpl(void *tplFileData);
#endif

struct GMA *g_load_raw_gma(char *name, struct TPL *tpl)
{
    struct GMA *gma;
    u32 size;
    DVDFileInfo *info;

    info = g_get_some_dvd_info_func_ptr();
    if (!g_some_dvd_open_func_ptr(name, info))
        return NULL;
    size = g_get_dvd_file_size_func_ptr(info);
    gma = os_alloc_from_heap_func_ptr((size + 0x1F) & ~0x1F);
    if (gma == NULL)
        g_panic_in_avload("alloc: <%s> not enough memory.", name);
    g_read_file_with_dvd_prio2_func_ptr(info, gma, size, 0);
#ifndef __MWERKS__
    pc_swap_gma_model(gma);
#endif
    g_some_dvd_close_func_ptr(info);
    g_some_empty_function_func_ptr(info);
    if (*(u32 *)gma != 0x47434D46)  /* 'GCMF' */
    {
        OSReport("invalid model format<%s>\n", name);
        return NULL;
    }
    g_init_gma_model_materials((struct GMAModel *)gma, tpl, NULL);  /* a raw GCMF file is one model */
    return gma;
}

struct GMA *g_load_gma(char *name, struct TPL *tpl)
{
    void *data;
    u32 size;
    struct GMA *gma;
    DVDFileInfo *info;

    info = g_get_some_dvd_info_func_ptr();
    if (!g_some_dvd_open_func_ptr(name, info))
        return NULL;
    size = g_get_dvd_file_size_func_ptr(info);
    gma = os_alloc_from_heap_func_ptr(((size + 0x1F) & ~0x1F) + 0x20);
    if (gma == NULL)
        g_panic_in_avload("alloc: <%s> not enough memory.", name);
    data = (u8 *)gma + 0x20;
    g_read_file_with_dvd_prio2_func_ptr(info, data, size, 0);
#ifndef __MWERKS__
    pc_swap_gma(data);
#endif
    g_some_dvd_close_func_ptr(info);
    g_some_empty_function_func_ptr(info);
    g_init_gma(gma, data, tpl);
    return gma;
}

void fn_80065BA8(struct GMAModel *model)
{
    if (model->texObjs != NULL)
        os_free_to_heap_func_ptr(model->texObjs);
    os_free_to_heap_func_ptr(model);
}

void g_something_freeing_heap(struct GMA *gma)
{
    int i;

    for (i = 0; i < gma->numModels; i++)
    {
        if (gma->modelEntries[i].model != NULL && gma->modelEntries[i].model->texObjs != NULL)
            os_free_to_heap_func_ptr(gma->modelEntries[i].model->texObjs);
    }
    if (!(gma->flags & 1))
        os_free_to_heap_func_ptr(gma);
}

struct TPLFileEntry
{
    u32 unk0;
    u32 unk4;
    u32 offset;
    u32 unkC;
};

void *fn_80065C94(struct TPLFileEntry *tpl, int index)
{
    return (u8 *)tpl + tpl[index].offset;
}

struct TPL *g_load_tpl(char *name)
{
    u32 size;
    struct TPL *tpl;
    u8 *data;
    DVDFileInfo *info;

    info = g_get_some_dvd_info_func_ptr();
    if (!g_some_dvd_open_func_ptr(name, info))
        return NULL;
    size = g_get_dvd_file_size_func_ptr(info);
    tpl = os_alloc_from_heap_func_ptr(((size + 0x1F) & ~0x1F) + 0x20);
    if (tpl == NULL)
        g_panic_in_avload("alloc: tex:<%s> not enough memory.", name);
    data = (u8 *)(((uptr)tpl + 0x3F) & ~0x1F);
    g_read_file_with_dvd_prio2_func_ptr(info, data, size, 0);
#ifndef __MWERKS__
    pc_swap_tpl(data);
#endif
    g_some_dvd_close_func_ptr(info);
    g_some_empty_function_func_ptr(info);
    tpl->numTextures = *(int *)data;
    tpl->texHeaders = (struct TPLTextureHeader *)(data + 4);
    tpl->fileData = data;
    tpl->flags = 0;
    return tpl;
}

void g_something_freeing_heap_2(struct TPL *tpl)
{
    if (!(tpl->flags & 1))
        os_free_to_heap_func_ptr(tpl);
}

void g_panic_in_avload(char *fmt, char *name)
{
    char buf[0x400];

    sprintf(buf, fmt, name);
    OSPanic("avload.c", 446, buf);
}

void *alloc_from_set_heap(u32 size)
{
    return os_alloc_from_heap_func_ptr(size);
}

void g_free_mem_to_heap_via_func_ptr(void *ptr)
{
    os_free_to_heap_func_ptr(ptr);
}

/* Number of LODs down to 4x4; 0 unless both sizes are powers of two. */
static inline int get_texture_max_lod(int width, int height)
{
    int i;
    int wBits = 0;
    int hBits = 0;
    int lod;

    for (i = 0; i < 10; i++)
    {
        if (width & (1 << i))
            wBits++;
        if (height & (1 << i))
            hBits++;
    }
    if (wBits > 1 || hBits > 1)
        return 0;
    if (width > height)
        width = height;
    lod = 0;
    while (width > 4)
    {
        width >>= 1;
        lod++;
    }
    return lod;
}

void g_init_gma_texture(struct GMATevLayer *layer, struct TPLTextureHeader *texHdr, struct TPL *tpl)
{
    void *imagePtr = tpl->fileData + texHdr->imageOffset;
    u8 maxLod;
    u8 lod;
    int wrapS;
    int wrapT;
    int minFilt;
    int magFilt;
    int format;

    if (texHdr->format & 0x100)
    {
        OSReport("invalid texture!\n");
        layer->texObj = NULL;
        return;
    }

    switch ((layer->flags >> 2) & 3)
    {
    case 2:
        wrapS = 2;  /* GX_MIRROR */
        break;
    case 1:
        wrapS = 1;  /* GX_REPEAT */
        break;
    default:
        wrapS = 0;  /* GX_CLAMP */
        break;
    }
    switch ((layer->flags >> 4) & 3)
    {
    case 2:
        wrapT = 2;
        break;
    case 1:
        wrapT = 1;
        break;
    default:
        wrapT = 0;
        break;
    }
    maxLod = (layer->flags >> 7) & 0xF;

    lod = get_texture_max_lod(texHdr->width, texHdr->height);

    if (lod == 0)
    {
        if (wrapT != 0 || wrapS != 0)
            OSReport("Waning: texture init : %dx%d texture not support repeat or mirror.\n",
                     texHdr->width, texHdr->height);
        wrapS = 0;
        wrapT = 0;
    }
    if (maxLod == 15)
        maxLod = lod;
    if (texHdr->maxLod != -1 && texHdr->maxLod < maxLod)
        maxLod = texHdr->maxLod;

    format = texHdr->format & 0x1F;
    switch (format)
    {
    case 0:   /* GX_TF_I4 */
    case 14:  /* GX_TF_CMPR */
        if (maxLod != 0)
            maxLod--;
        break;
    }

    GXInitTexObj(layer->texObj, imagePtr, texHdr->width, texHdr->height, format, wrapS, wrapT,
                 maxLod != 0);
    layer->imagePtr = imagePtr;

    if (layer->flags & 0x800)
    {
        magFilt = 0;  /* GX_NEAR */
        if (maxLod != 0)
            minFilt = 4;  /* GX_NEAR_MIP_LIN */
        else
            minFilt = 2;  /* GX_NEAR_MIP_NEAR */
    }
    else
    {
        magFilt = 1;  /* GX_LINEAR */
        if (maxLod != 0)
            minFilt = 5;  /* GX_LIN_MIP_LIN */
        else
            minFilt = 3;  /* GX_LIN_MIP_NEAR */
    }
    GXInitTexObjLOD(layer->texObj, minFilt, magFilt, 0.0f, maxLod, layer->lodBias / 10.0f, 0,
                    (layer->flags >> 6) & 1, layer->maxAniso);
}

void *os_alloc_from_heap_wrapper(u32 size)
{
    return OSAllocFromHeap(currentHeap, size);
}

void os_free_to_heap_wrapper(void *ptr)
{
#ifdef __MWERKS__
    OSFreeToHeap(currentHeap, ptr);
#else
    /* PC port: the scene teardown frees after currentHeap moved on to the next
     * scene's heap; OSFreeToHeap on GC trusts the heap argument, the port's
     * checks ownership, so free to the heap that owns the block */
    void pc_free_to_owning_heap(void *ptr);
    pc_free_to_owning_heap(ptr);
#endif
}

static DVDFileInfo s_dvdFileInfo;

DVDFileInfo *g_get_some_dvd_file_info(void)
{
    return &s_dvdFileInfo;
}

int dvd_open_wrapper(char *name, DVDFileInfo *info)
{
    return DVDOpen(name, info);
}

u32 fn_80066230(DVDFileInfo *info)
{
    return *(u32 *)((u8 *)info + 0x34);
}

int dvd_read_with_prio2(DVDFileInfo *info, void *buf, int size, int offset)
{
    return DVDReadPrio(info, buf, size, offset, 2);
}

int dvd_close_wrapper(DVDFileInfo *info)
{
    return DVDClose(info);
}

void fn_8006627C(DVDFileInfo *info)
{
}
