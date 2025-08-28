#pragma once
#define _CRT_SECURE_NO_WARNINGS

#include "bmpfuncs.h"
#include "ObjParser.h"
#include <GL/glut.h>
#include <GL/glext.h>
#include <stdio.h>

GLuint g_nCubeTex, textureSupportBlock, textureSupportCylinder, textureSupportFloor,
	textureAxisTop, textureAxisCylinder, textureDiskTorus, textureDiskSeat;
int cubetex = 1;

void cubeBoxTexture();
void draw_cubeBox();
void supportBlockTextureMapping();
void supportCylinderTextureMapping();
void supportFloorTextureMapping();
void axisTopTextureMapping();
void axisCylinderTextureMapping();
void diskTorusTextureMapping();
void diskSeatTextureMapping();

void cubeBoxTexture() {
	int width, height, channels;

	uchar *img0, *img1, *img2, *img3, *img4, *img5;
	img0 = readImageData("cubebox/lake_posx.bmp", &width, &height, &channels);
	img1 = readImageData("cubebox/lake_negx.bmp", &width, &height, &channels);
	img2 = readImageData("cubebox/lake_posy.bmp", &width, &height, &channels);
	img3 = readImageData("cubebox/lake_negy.bmp", &width, &height, &channels);
	img4 = readImageData("cubebox/lake_posz.bmp", &width, &height, &channels);
	img5 = readImageData("cubebox/lake_negz.bmp", &width, &height, &channels);

	if (cubetex == 2) {
		img0 = readImageData("cubebox/park_posx.bmp", &width, &height, &channels);
		img1 = readImageData("cubebox/park_negx.bmp", &width, &height, &channels);
		img2 = readImageData("cubebox/park_posy.bmp", &width, &height, &channels);
		img3 = readImageData("cubebox/park_negy.bmp", &width, &height, &channels);
		img4 = readImageData("cubebox/park_posz.bmp", &width, &height, &channels);
		img5 = readImageData("cubebox/park_negz.bmp", &width, &height, &channels);
	}

	if (cubetex == 3) {
		img0 = readImageData("cubebox/city_posx.bmp", &width, &height, &channels);
		img1 = readImageData("cubebox/city_negx.bmp", &width, &height, &channels);
		img2 = readImageData("cubebox/city_posy.bmp", &width, &height, &channels);
		img3 = readImageData("cubebox/city_negy.bmp", &width, &height, &channels);
		img4 = readImageData("cubebox/city_posz.bmp", &width, &height, &channels);
		img5 = readImageData("cubebox/city_negz.bmp", &width, &height, &channels);
	}

	if (cubetex == 4) {
		img0 = readImageData("cubebox/beach_posx.bmp", &width, &height, &channels);
		img1 = readImageData("cubebox/beach_negx.bmp", &width, &height, &channels);
		img2 = readImageData("cubebox/beach_posy.bmp", &width, &height, &channels);
		img3 = readImageData("cubebox/beach_negy.bmp", &width, &height, &channels);
		img4 = readImageData("cubebox/beach_posz.bmp", &width, &height, &channels);
		img5 = readImageData("cubebox/beach_negz.bmp", &width, &height, &channels);
	}

	if (cubetex == 5) {
		img0 = readImageData("cubebox/snowfield_posx.bmp", &width, &height, &channels);
		img1 = readImageData("cubebox/snowfield_negx.bmp", &width, &height, &channels);
		img2 = readImageData("cubebox/snowfield_posy.bmp", &width, &height, &channels);
		img3 = readImageData("cubebox/snowfield_negy.bmp", &width, &height, &channels);
		img4 = readImageData("cubebox/snowfield_posz.bmp", &width, &height, &channels);
		img5 = readImageData("cubebox/snowfield_negz.bmp", &width, &height, &channels);
	}

	if (cubetex == 6) {
		img0 = readImageData("cubebox/citadella_posx.bmp", &width, &height, &channels);
		img1 = readImageData("cubebox/citadella_negx.bmp", &width, &height, &channels);
		img2 = readImageData("cubebox/citadella_posy.bmp", &width, &height, &channels);
		img3 = readImageData("cubebox/citadella_negy.bmp", &width, &height, &channels);
		img4 = readImageData("cubebox/citadella_posz.bmp", &width, &height, &channels);
		img5 = readImageData("cubebox/citadella_negz.bmp", &width, &height, &channels);
	}

	glGenTextures(1, &g_nCubeTex);
	glBindTexture(GL_TEXTURE_CUBE_MAP, g_nCubeTex);
	glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X, 0, GL_RGBA, width,
		height, 0, GL_RGB, GL_UNSIGNED_BYTE, img0);
	glTexImage2D(GL_TEXTURE_CUBE_MAP_NEGATIVE_X, 0, GL_RGBA, width,
		height, 0, GL_RGB, GL_UNSIGNED_BYTE, img1);
	glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_Y, 0, GL_RGBA, width,
		height, 0, GL_RGB, GL_UNSIGNED_BYTE, img2);
	glTexImage2D(GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, 0, GL_RGBA, width,
		height, 0, GL_RGB, GL_UNSIGNED_BYTE, img3);
	glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_Z, 0, GL_RGBA, width,
		height, 0, GL_RGB, GL_UNSIGNED_BYTE, img4);
	glTexImage2D(GL_TEXTURE_CUBE_MAP_NEGATIVE_Z, 0, GL_RGBA, width,
		height, 0, GL_RGB, GL_UNSIGNED_BYTE, img5);

	glBindTexture(GL_TEXTURE_CUBE_MAP, g_nCubeTex);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

	glTexGeni(GL_S, GL_TEXTURE_GEN_MODE, GL_REFLECTION_MAP);
	glTexGeni(GL_T, GL_TEXTURE_GEN_MODE, GL_REFLECTION_MAP);
	glTexGeni(GL_R, GL_TEXTURE_GEN_MODE, GL_REFLECTION_MAP);
}



void supportBlockTextureMapping() {
	int imgWidth, imgHeight, channels;
	uchar* img = readImageData("texture/support_block.bmp", &imgWidth, &imgHeight, &channels);

	int texNum = 1;
	glGenTextures(texNum, &textureSupportBlock);
	glBindTexture(GL_TEXTURE_2D, textureSupportBlock);
	glTexImage2D(GL_TEXTURE_2D, 0, 3, imgWidth, imgHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, img);


	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	//gluBuild2DMipmaps(GL_TEXTURE_2D, 3, imgWidth, imgHeight, GL_RGB, GL_UNSIGNED_BYTE, img);
}

void supportCylinderTextureMapping() {
	int imgWidth, imgHeight, channels;
	uchar* img = readImageData("texture/support_cylinder.bmp", &imgWidth, &imgHeight, &channels);

	int texNum = 1;
	glGenTextures(texNum, &textureSupportCylinder);
	glBindTexture(GL_TEXTURE_2D, textureSupportCylinder);
	glTexImage2D(GL_TEXTURE_2D, 0, 3, imgWidth, imgHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, img);


	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	//gluBuild2DMipmaps(GL_TEXTURE_2D, 3, imgWidth, imgHeight, GL_RGB, GL_UNSIGNED_BYTE, img);
}

void supportFloorTextureMapping() {
	int imgWidth, imgHeight, channels;
	uchar* img = readImageData("texture/support_floor.bmp", &imgWidth, &imgHeight, &channels);

	int texNum = 1;
	glGenTextures(texNum, &textureSupportFloor);
	glBindTexture(GL_TEXTURE_2D, textureSupportFloor);
	glTexImage2D(GL_TEXTURE_2D, 0, 3, imgWidth, imgHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, img);


	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	//gluBuild2DMipmaps(GL_TEXTURE_2D, 3, imgWidth, imgHeight, GL_RGB, GL_UNSIGNED_BYTE, img);
}

void axisTopTextureMapping() {
	int imgWidth, imgHeight, channels;
	uchar* img = readImageData("texture/axis_top.bmp", &imgWidth, &imgHeight, &channels);

	int texNum = 1;
	glGenTextures(texNum, &textureAxisTop);
	glBindTexture(GL_TEXTURE_2D, textureAxisTop);
	glTexImage2D(GL_TEXTURE_2D, 0, 3, imgWidth, imgHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, img);


	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	//gluBuild2DMipmaps(GL_TEXTURE_2D, 3, imgWidth, imgHeight, GL_RGB, GL_UNSIGNED_BYTE, img);
}

void axisCylinderTextureMapping() {
	int imgWidth, imgHeight, channels;
	uchar* img = readImageData("texture/axis_cylinder.bmp", &imgWidth, &imgHeight, &channels);

	int texNum = 1;
	glGenTextures(texNum, &textureAxisCylinder);
	glBindTexture(GL_TEXTURE_2D, textureAxisCylinder);
	glTexImage2D(GL_TEXTURE_2D, 0, 3, imgWidth, imgHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, img);


	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	//gluBuild2DMipmaps(GL_TEXTURE_2D, 3, imgWidth, imgHeight, GL_RGB, GL_UNSIGNED_BYTE, img);
}

void diskTorusTextureMapping() {
	int imgWidth, imgHeight, channels;
	uchar* img = readImageData("texture/disk_torus.bmp", &imgWidth, &imgHeight, &channels);

	int texNum = 1;
	glGenTextures(texNum, &textureDiskTorus);
	glBindTexture(GL_TEXTURE_2D, textureDiskTorus);
	glTexImage2D(GL_TEXTURE_2D, 0, 3, imgWidth, imgHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, img);


	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	//gluBuild2DMipmaps(GL_TEXTURE_2D, 3, imgWidth, imgHeight, GL_RGB, GL_UNSIGNED_BYTE, img);
}

void diskSeatTextureMapping() {
	int imgWidth, imgHeight, channels;
	uchar* img = readImageData("texture/disk_seat.bmp", &imgWidth, &imgHeight, &channels);

	int texNum = 1;
	glGenTextures(texNum, &textureDiskSeat);
	glBindTexture(GL_TEXTURE_2D, textureDiskSeat);
	glTexImage2D(GL_TEXTURE_2D, 0, 3, imgWidth, imgHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, img);


	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	gluBuild2DMipmaps(GL_TEXTURE_2D, 3, imgWidth, imgHeight, GL_RGB, GL_UNSIGNED_BYTE, img);
}