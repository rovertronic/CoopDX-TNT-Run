Lights1 tnt_tntmat_layer5_lights = gdSPDefLights1(
	0x7F, 0x7F, 0x7F,
	0xFF, 0xFF, 0xFF, 0x28, 0x28, 0x28);

Texture tnt_dissolve_i8[] = {
	#include "actors/tnt/dissolve.i8.inc.c"
};

Texture tnt_TNTsand_rgba16[] = {
	#include "actors/tnt/TNTsand.rgba16.inc.c"
};

Vtx tnt_Cube_mesh_layer_5_vtx_cull[8] = {
	{{{-100, -100, 100}, 0, {0, 0}, {0x00, 0x00, 0x00, 0x00}}},
	{{{-100, 300, 100}, 0, {0, 0}, {0x00, 0x00, 0x00, 0x00}}},
	{{{-100, 300, -100}, 0, {0, 0}, {0x00, 0x00, 0x00, 0x00}}},
	{{{-100, -100, -100}, 0, {0, 0}, {0x00, 0x00, 0x00, 0x00}}},
	{{{100, -100, 100}, 0, {0, 0}, {0x00, 0x00, 0x00, 0x00}}},
	{{{100, 300, 100}, 0, {0, 0}, {0x00, 0x00, 0x00, 0x00}}},
	{{{100, 300, -100}, 0, {0, 0}, {0x00, 0x00, 0x00, 0x00}}},
	{{{100, -100, -100}, 0, {0, 0}, {0x00, 0x00, 0x00, 0x00}}},
};

Vtx tnt_Cube_mesh_layer_5_vtx_0[40] = {
	{{{100, 300, 100}, 0, {513, 511}, {0x00, 0x00, 0x7F, 0xFF}}},
	{{{-100, 300, 100}, 0, {1023, 511}, {0x00, 0x00, 0x7F, 0xFF}}},
	{{{-100, 100, 100}, 0, {1023, 1}, {0x00, 0x00, 0x7F, 0xFF}}},
	{{{100, 100, 100}, 0, {513, 1}, {0x00, 0x00, 0x7F, 0xFF}}},
	{{{100, -100, 100}, 0, {511, 1023}, {0x00, 0x00, 0x7F, 0xFF}}},
	{{{100, 100, 100}, 0, {511, 513}, {0x00, 0x00, 0x7F, 0xFF}}},
	{{{-100, 100, 100}, 0, {1, 513}, {0x00, 0x00, 0x7F, 0xFF}}},
	{{{-100, -100, 100}, 0, {1, 1023}, {0x00, 0x00, 0x7F, 0xFF}}},
	{{{-100, -100, 100}, 0, {511, 1023}, {0x81, 0x00, 0x00, 0xFF}}},
	{{{-100, 100, 100}, 0, {511, 513}, {0x81, 0x00, 0x00, 0xFF}}},
	{{{-100, 100, -100}, 0, {1, 513}, {0x81, 0x00, 0x00, 0xFF}}},
	{{{-100, -100, -100}, 0, {1, 1023}, {0x81, 0x00, 0x00, 0xFF}}},
	{{{-100, -100, -100}, 0, {1, 511}, {0x00, 0x81, 0x00, 0xFF}}},
	{{{100, -100, -100}, 0, {511, 511}, {0x00, 0x81, 0x00, 0xFF}}},
	{{{100, -100, 100}, 0, {511, 1}, {0x00, 0x81, 0x00, 0xFF}}},
	{{{-100, -100, 100}, 0, {1, 1}, {0x00, 0x81, 0x00, 0xFF}}},
	{{{100, -100, -100}, 0, {511, 1023}, {0x7F, 0x00, 0x00, 0xFF}}},
	{{{100, 100, -100}, 0, {511, 513}, {0x7F, 0x00, 0x00, 0xFF}}},
	{{{100, 100, 100}, 0, {1, 513}, {0x7F, 0x00, 0x00, 0xFF}}},
	{{{100, -100, 100}, 0, {1, 1023}, {0x7F, 0x00, 0x00, 0xFF}}},
	{{{-100, -100, -100}, 0, {511, 1023}, {0x00, 0x00, 0x81, 0xFF}}},
	{{{-100, 100, -100}, 0, {511, 513}, {0x00, 0x00, 0x81, 0xFF}}},
	{{{100, 100, -100}, 0, {1, 513}, {0x00, 0x00, 0x81, 0xFF}}},
	{{{100, -100, -100}, 0, {1, 1023}, {0x00, 0x00, 0x81, 0xFF}}},
	{{{-100, 300, 100}, 0, {513, 511}, {0x81, 0x00, 0x00, 0xFF}}},
	{{{-100, 300, -100}, 0, {1023, 511}, {0x81, 0x00, 0x00, 0xFF}}},
	{{{-100, 100, -100}, 0, {1023, 1}, {0x81, 0x00, 0x00, 0xFF}}},
	{{{-100, 100, 100}, 0, {513, 1}, {0x81, 0x00, 0x00, 0xFF}}},
	{{{-100, 300, -100}, 0, {513, 511}, {0x00, 0x7F, 0x00, 0xFF}}},
	{{{-100, 300, 100}, 0, {513, 1}, {0x00, 0x7F, 0x00, 0xFF}}},
	{{{100, 300, 100}, 0, {1023, 1}, {0x00, 0x7F, 0x00, 0xFF}}},
	{{{100, 300, -100}, 0, {1023, 511}, {0x00, 0x7F, 0x00, 0xFF}}},
	{{{100, 300, -100}, 0, {513, 511}, {0x7F, 0x00, 0x00, 0xFF}}},
	{{{100, 300, 100}, 0, {1023, 511}, {0x7F, 0x00, 0x00, 0xFF}}},
	{{{100, 100, 100}, 0, {1023, 1}, {0x7F, 0x00, 0x00, 0xFF}}},
	{{{100, 100, -100}, 0, {513, 1}, {0x7F, 0x00, 0x00, 0xFF}}},
	{{{-100, 300, -100}, 0, {513, 511}, {0x00, 0x00, 0x81, 0xFF}}},
	{{{100, 300, -100}, 0, {1023, 511}, {0x00, 0x00, 0x81, 0xFF}}},
	{{{100, 100, -100}, 0, {1023, 1}, {0x00, 0x00, 0x81, 0xFF}}},
	{{{-100, 100, -100}, 0, {513, 1}, {0x00, 0x00, 0x81, 0xFF}}},
};

Gfx tnt_Cube_mesh_layer_5_tri_0[] = {
	gsSPVertex(tnt_Cube_mesh_layer_5_vtx_0 + 0, 40, 0),
	gsSP2Triangles(0, 1, 2, 0, 0, 2, 3, 0),
	gsSP2Triangles(4, 5, 6, 0, 4, 6, 7, 0),
	gsSP2Triangles(8, 9, 10, 0, 8, 10, 11, 0),
	gsSP2Triangles(12, 13, 14, 0, 12, 14, 15, 0),
	gsSP2Triangles(16, 17, 18, 0, 16, 18, 19, 0),
	gsSP2Triangles(20, 21, 22, 0, 20, 22, 23, 0),
	gsSP2Triangles(24, 25, 26, 0, 24, 26, 27, 0),
	gsSP2Triangles(28, 29, 30, 0, 28, 30, 31, 0),
	gsSP2Triangles(32, 33, 34, 0, 32, 34, 35, 0),
	gsSP2Triangles(36, 37, 38, 0, 36, 38, 39, 0),
	gsSPEndDisplayList(),
};


Gfx mat_tnt_tntmat_layer5[] = {
	gsSPSetLights1(tnt_tntmat_layer5_lights),
	gsDPPipeSync(),
	gsDPSetCombineLERP(TEXEL1, 0, SHADE, 0, TEXEL0, 0, ENVIRONMENT, ENVIRONMENT, TEXEL1, 0, SHADE, 0, TEXEL0, 0, ENVIRONMENT, ENVIRONMENT),
	gsDPSetAlphaDither(G_AD_NOISE),
	gsDPSetTextureFilter(G_TF_POINT),
	gsDPSetRenderMode(G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2),
	gsSPTexture(65535, 65535, 0, 0, 1),
	gsDPSetTextureImage(G_IM_FMT_I, G_IM_SIZ_8b_LOAD_BLOCK, 1, tnt_dissolve_i8),
	gsDPSetTile(G_IM_FMT_I, G_IM_SIZ_8b_LOAD_BLOCK, 0, 0, 7, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0),
	gsDPLoadBlock(7, 0, 0, 511, 512),
	gsDPSetTile(G_IM_FMT_I, G_IM_SIZ_8b, 4, 0, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 5, 0, G_TX_WRAP | G_TX_NOMIRROR, 5, 0),
	gsDPSetTileSize(0, 0, 0, 124, 124),
	gsDPSetTextureImage(G_IM_FMT_RGBA, G_IM_SIZ_16b_LOAD_BLOCK, 1, tnt_TNTsand_rgba16),
	gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b_LOAD_BLOCK, 0, 128, 6, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0, G_TX_WRAP | G_TX_NOMIRROR, 0, 0),
	gsDPLoadBlock(6, 0, 0, 1023, 256),
	gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b, 8, 128, 1, 0, G_TX_CLAMP | G_TX_NOMIRROR, 5, 0, G_TX_CLAMP | G_TX_NOMIRROR, 5, 0),
	gsDPSetTileSize(1, 0, 0, 124, 124),
	gsSPEndDisplayList(),
};

Gfx mat_revert_tnt_tntmat_layer5[] = {
	gsDPPipeSync(),
	gsDPSetAlphaDither(G_AD_DISABLE),
	gsDPSetTextureFilter(G_TF_BILERP),
	gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
	gsSPEndDisplayList(),
};

Gfx tnt_Cube_mesh_layer_5[] = {
	gsSPClearGeometryMode(G_LIGHTING),
	gsSPVertex(tnt_Cube_mesh_layer_5_vtx_cull + 0, 8, 0),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPCullDisplayList(0, 7),
	gsSPDisplayList(mat_tnt_tntmat_layer5),
	gsSPDisplayList(tnt_Cube_mesh_layer_5_tri_0),
	gsSPDisplayList(mat_revert_tnt_tntmat_layer5),
	gsDPPipeSync(),
	gsSPSetGeometryMode(G_LIGHTING),
	gsSPClearGeometryMode(G_TEXTURE_GEN),
	gsDPSetCombineLERP(0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT, 0, 0, 0, SHADE, 0, 0, 0, ENVIRONMENT),
	gsSPTexture(65535, 65535, 0, 0, 0),
	gsDPSetEnvColor(255, 255, 255, 255),
	gsDPSetAlphaCompare(G_AC_NONE),
	gsSPEndDisplayList(),
};

