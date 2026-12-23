#include "game.h"

typedef struct Vec { f32 x, y, z; } Vec;

/* One joint of a model file. A negative parent stands for the object itself. */
typedef struct Joint {
    u8 pad0;
    s8 parent;
    u8 pad2[2];
    Vec position;
} Joint;

typedef struct ModelFile {
    Joint *joints;
    u8 pad4[0x19 - 4];
    u8 jointCount;
} ModelFile;

/* Offsets of model files, counted from the start of the archive. */
typedef struct Archive {
    u32 count;
    u32 offsets[1];
} Archive;

typedef struct MeshNode {
    u8 pad0[4];
    ModelFile *file;
    void *textures;
    u8 padC[0x40 - 0xC];
    Joint *joints;
} MeshNode;

/* An object, or one of the joints linked to it at 0x84. A joint is only 0x14C bytes long, so the fields
   from 0x160 on belong to the object. */
typedef struct Object Object;
struct Object {
    f32 matrix[3][4];
    u8 pad30[0x60 - 0x30];
    Vec position;
    u8 pad6C[0x84 - 0x6C];
    Object *next;
    u8 pad88[0x96 - 0x88];
    u8 jointCount;
    u8 kind;
    u8 pad98[0xA0 - 0x98];
    Vec vectorA0;
    Vec vectorAC;
    u8 padB8[0xC4 - 0xB8];
    void (*callbackC4)(Object *);
    union {
        MeshNode *meshes;
        Object *parent;
    } linkC8;
    f32 matrixCC[3][4];
    u8 padFC[0x10C - 0xFC];
    void *texObjs;
    s32 texObjCount;
    u8 pad114[0x160 - 0x114];
    Archive *archive;
    void *textures;
    u8 pad168[0x170 - 0x168];
    ModelFile *file;
    u8 pad174[0x17C - 0x174];
    u32 visible[2];
};

void *memset(void *, int, u32);
void PSMTXIdentity(f32 (*)[4]);
void PSMTXTrans(f32 (*)[4], f32, f32, f32);
MeshNode *fn_8019BFA8(void);
Object *fn_8019C090(void);
Object *fn_8019D610(Object *, int);
void fn_801A4A6C(Object *);
s32 fn_801A4EF8(MeshNode **, MeshNode *, u8 *);
void fn_801A5484(void *, s32, void *, s32);
void fn_801A596C(Object *);
void fn_801A5A08(Object *);
void fn_801A6D74(Object *, Object *, MeshNode *);
void fn_801A8990(Object *);

/* Builds the mesh list and the joint list of an object from its model files, and its texture objects
   if `initTextures` is set. `buffer` receives the vertex copies of the meshes. Returns the number of
   bytes used, or 0x80000000 when no mesh or joint is free. */
s32 fn_801A51B4(Object *object, u8 *buffer, s32 initTextures)
{
    ModelFile *file;
    Joint *joints;
    MeshNode *mesh;
    Object *joint;
    s32 used;
    u32 i;

    memset(object->visible, 0xFF, sizeof(object->visible));
    file = NULL;
    joints = NULL;
    mesh = NULL;
    used = 0;
    if (object->kind != 5) {
        Archive *archive = object->archive;
        for (i = 0; i < archive->count; i++) {
            file = (ModelFile *)(archive->offsets[i] + (u32)archive);
            if (i == 0) joints = file->joints;
            mesh = fn_8019BFA8();
            if (mesh == NULL) return 0x80000000;
            mesh->file = file;
            mesh->textures = object->textures;
            mesh->joints = joints;
            used += (fn_801A4EF8(&object->linkC8.meshes, mesh, buffer + used) + 31) & ~31;
        }
    } else {
        file = object->file;
        joints = file->joints;
        mesh = fn_8019BFA8();
        if (mesh == NULL) return 0x80000000;
        mesh->file = file;
        mesh->textures = object->textures;
        mesh->joints = joints;
        used += (fn_801A4EF8(&object->linkC8.meshes, mesh, buffer + used) + 31) & ~31;
    }
    object->jointCount = file->jointCount;
    if (initTextures) fn_801A5484(object->texObjs, object->texObjCount, mesh->textures, 0);

    joint = object;
    joints = mesh->joints;
    for (i = 0; i < object->jointCount; i++) {
        Object *child = fn_8019C090();
        if (child == NULL) return 0x80000000;
        child->position.x = joints->position.x;
        child->position.y = joints->position.y;
        child->position.z = joints->position.z;
        joints++;
        joint->next = child;
        joint = child;
    }

    joints = mesh->joints;
    joint = object->next;
    for (i = 0; i < object->jointCount; i++) {
        s8 parent = joints->parent;
        joints++;
        if (parent < 0) {
            joint->linkC8.parent = object;
        } else {
            joint->linkC8.parent = fn_8019D610(object->next, parent);
        }
        joint = joint->next;
    }

    PSMTXIdentity(object->matrix);
    fn_801A596C(object);
    fn_801A5A08(object);
    for (joint = object->next; joint != NULL; joint = joint->next) {
        PSMTXIdentity(joint->matrixCC);
        joint->matrixCC[0][3] = -joint->matrix[0][3];
        joint->matrixCC[1][3] = -joint->matrix[1][3];
        joint->matrixCC[2][3] = -joint->matrix[2][3];
    }
    PSMTXTrans(object->matrix, object->position.x, object->position.y, object->position.z);
    fn_801A596C(object);
    fn_801A5A08(object);
    for (joint = object->next; joint != NULL; joint = joint->next) {
        joint->vectorAC = joint->vectorA0;
    }
    object->callbackC4 = fn_801A4A6C;
    fn_801A6D74(object, object->next, object->linkC8.meshes);
    fn_801A8990(object);
    return (used + 31) & ~31;
}
