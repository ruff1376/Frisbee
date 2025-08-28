#pragma once
#define _CRT_SECURE_NO_WARNINGS

#include "bmpfuncs.h"
#include "ObjParser.h"
#include "texture.h"
#include <GL/glut.h>
#include <GL/glext.h>
#include <stdio.h>
#include <string.h>

void draw_cubeBox();
void draw_obj(ObjParser *objParser);
void draw_texture_object(ObjParser *objParser, GLuint textureObject);
void draw_string(void *font, const char* str, float x_position, float y_position, float red, float green, float blue);

void draw_cubeBox() {
	glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
	glDisable(GL_LIGHTING);
	glDisable(GL_TEXTURE_GEN_S);
	glDisable(GL_TEXTURE_GEN_T);
	glDisable(GL_TEXTURE_GEN_R);
	glEnable(GL_TEXTURE_CUBE_MAP);
	glBindTexture(GL_TEXTURE_CUBE_MAP, g_nCubeTex);
	float g_nCubeSize = 100.0f;
	glBegin(GL_QUADS);

	//px
	glTexCoord3d(1.0, -1.0, -1.0); glVertex3f(g_nCubeSize, -g_nCubeSize, -g_nCubeSize);
	glTexCoord3d(1.0, -1.0, 1.0); glVertex3f(g_nCubeSize, -g_nCubeSize, g_nCubeSize);
	glTexCoord3d(1.0, 1.0, 1.0); glVertex3f(g_nCubeSize, g_nCubeSize, g_nCubeSize);
	glTexCoord3d(1.0, 1.0, -1.0); glVertex3f(g_nCubeSize, g_nCubeSize, -g_nCubeSize);

	//nx
	glTexCoord3d(-1.0, -1.0, -1.0); glVertex3f(-g_nCubeSize, -g_nCubeSize, -g_nCubeSize);
	glTexCoord3d(-1.0, -1.0, 1.0); glVertex3f(-g_nCubeSize, -g_nCubeSize, g_nCubeSize);
	glTexCoord3d(-1.0, 1.0, 1.0); glVertex3f(-g_nCubeSize, g_nCubeSize, g_nCubeSize);
	glTexCoord3d(-1.0, 1.0, -1.0); glVertex3f(-g_nCubeSize, g_nCubeSize, -g_nCubeSize);

	//py
	glTexCoord3d(1.0, 1.0, 1.0); glVertex3f(g_nCubeSize, g_nCubeSize, g_nCubeSize);
	glTexCoord3d(-1.0, 1.0, 1.0); glVertex3f(-g_nCubeSize, g_nCubeSize, g_nCubeSize);
	glTexCoord3d(-1.0, 1.0, -1.0); glVertex3f(-g_nCubeSize, g_nCubeSize, -g_nCubeSize);
	glTexCoord3d(1.0, 1.0, -1.0); glVertex3f(g_nCubeSize, g_nCubeSize, -g_nCubeSize);

	//ny
	glTexCoord3d(1.0, -1.0, 1.0); glVertex3f(g_nCubeSize, -g_nCubeSize, g_nCubeSize);
	glTexCoord3d(-1.0, -1.0, 1.0); glVertex3f(-g_nCubeSize, -g_nCubeSize, g_nCubeSize);
	glTexCoord3d(-1.0, -1.0, -1.0); glVertex3f(-g_nCubeSize, -g_nCubeSize, -g_nCubeSize);
	glTexCoord3d(1.0, -1.0, -1.0); glVertex3f(g_nCubeSize, -g_nCubeSize, -g_nCubeSize);

	//pz
	glTexCoord3d(1.0, -1.0, 1.0); glVertex3f(g_nCubeSize, -g_nCubeSize, g_nCubeSize);
	glTexCoord3d(-1.0, -1.0, 1.0); glVertex3f(-g_nCubeSize, -g_nCubeSize, g_nCubeSize);
	glTexCoord3d(-1.0, 1.0, 1.0); glVertex3f(-g_nCubeSize, g_nCubeSize, g_nCubeSize);
	glTexCoord3d(1.0, 1.0, 1.0); glVertex3f(g_nCubeSize, g_nCubeSize, g_nCubeSize);

	//nz
	glTexCoord3d(1.0, -1.0, -1.0); glVertex3f(g_nCubeSize, -g_nCubeSize, -g_nCubeSize);
	glTexCoord3d(-1.0, -1.0, -1.0); glVertex3f(-g_nCubeSize, -g_nCubeSize, -g_nCubeSize);
	glTexCoord3d(-1.0, 1.0, -1.0); glVertex3f(-g_nCubeSize, g_nCubeSize, -g_nCubeSize);
	glTexCoord3d(1.0, 1.0, -1.0); glVertex3f(g_nCubeSize, g_nCubeSize, -g_nCubeSize);

	glEnd();
}

void draw_obj(ObjParser *objParser) {
	glBegin(GL_TRIANGLES);
	for (unsigned int n = 0; n < objParser->getFaceSize(); n += 3) {
		glNormal3f(objParser->normal[objParser->normalIdx[n] - 1].x,
			objParser->normal[objParser->normalIdx[n] - 1].y,
			objParser->normal[objParser->normalIdx[n] - 1].z);
		glVertex3f(objParser->vertices[objParser->vertexIdx[n] - 1].x,
			objParser->vertices[objParser->vertexIdx[n] - 1].y,
			objParser->vertices[objParser->vertexIdx[n] - 1].z);

		glNormal3f(objParser->normal[objParser->normalIdx[n + 1] - 1].x,
			objParser->normal[objParser->normalIdx[n + 1] - 1].y,
			objParser->normal[objParser->normalIdx[n + 1] - 1].z);
		glVertex3f(objParser->vertices[objParser->vertexIdx[n + 1] - 1].x,
			objParser->vertices[objParser->vertexIdx[n + 1] - 1].y,
			objParser->vertices[objParser->vertexIdx[n + 1] - 1].z);

		glNormal3f(objParser->normal[objParser->normalIdx[n + 2] - 1].x,
			objParser->normal[objParser->normalIdx[n + 2] - 1].y,
			objParser->normal[objParser->normalIdx[n + 2] - 1].z);
		glVertex3f(objParser->vertices[objParser->vertexIdx[n + 2] - 1].x,
			objParser->vertices[objParser->vertexIdx[n + 2] - 1].y,
			objParser->vertices[objParser->vertexIdx[n + 2] - 1].z);
	}
	glEnd();
}

void draw_texture_object(ObjParser *objParser, GLuint textureObject) {
	glDisable(GL_BLEND);
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textureObject);
	glBegin(GL_TRIANGLES);
	for (unsigned int n = 0; n < objParser->getFaceSize(); n += 3) {
		glTexCoord2f(objParser->textures[objParser->textureIdx[n] - 1].x,
			objParser->textures[objParser->textureIdx[n] - 1].y);
		glNormal3f(objParser->normal[objParser->normalIdx[n] - 1].x,
			objParser->normal[objParser->normalIdx[n] - 1].y,
			objParser->normal[objParser->normalIdx[n] - 1].z);
		glVertex3f(objParser->vertices[objParser->vertexIdx[n] - 1].x,
			objParser->vertices[objParser->vertexIdx[n] - 1].y,
			objParser->vertices[objParser->vertexIdx[n] - 1].z);

		glTexCoord2f(objParser->textures[objParser->textureIdx[n + 1] - 1].x,
			objParser->textures[objParser->textureIdx[n + 1] - 1].y);
		glNormal3f(objParser->normal[objParser->normalIdx[n + 1] - 1].x,
			objParser->normal[objParser->normalIdx[n + 1] - 1].y,
			objParser->normal[objParser->normalIdx[n + 1] - 1].z);
		glVertex3f(objParser->vertices[objParser->vertexIdx[n + 1] - 1].x,
			objParser->vertices[objParser->vertexIdx[n + 1] - 1].y,
			objParser->vertices[objParser->vertexIdx[n + 1] - 1].z);

		glTexCoord2f(objParser->textures[objParser->textureIdx[n + 2] - 1].x,
			objParser->textures[objParser->textureIdx[n + 2] - 1].y);
		glNormal3f(objParser->normal[objParser->normalIdx[n + 2] - 1].x,
			objParser->normal[objParser->normalIdx[n + 2] - 1].y,
			objParser->normal[objParser->normalIdx[n + 2] - 1].z);
		glVertex3f(objParser->vertices[objParser->vertexIdx[n + 2] - 1].x,
			objParser->vertices[objParser->vertexIdx[n + 2] - 1].y,
			objParser->vertices[objParser->vertexIdx[n + 2] - 1].z);
	}
	glEnd();
	glEnable(GL_BLEND);
}

void draw_string(void *font, const char* str, float x_position, float y_position, float red, float green, float blue) {
	glPushAttrib(GL_LIGHTING_BIT);
	glDisable(GL_LIGHTING);
	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	gluOrtho2D(-5, 5, -5, 5);

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();
	glColor3f(red, green, blue);
	glRasterPos3f(x_position, y_position, 0);
	for (unsigned int i = 0; i < strlen(str); i++)
		glutBitmapCharacter(font, str[i]);
	glPopMatrix();
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);
	glPopAttrib();
}