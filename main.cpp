#pragma comment(lib, "winmm.lib")
#define _USE_MATH_DEFINES
#define _CRT_SECURE_NO_WARNINGS

#include "bmpfuncs.h"
#include "ObjParser.h"
#include "texture.h"
#include "draw.h"
#include <GL/glut.h>
#include <GL/glext.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <mmsystem.h>

int current_width, current_height;
GLfloat xy_trans[16] = {
		1, 0, 0, 0,
		0, 1, 0, 0,
		0, 0, -1, 0,
		0, 0, 0, 1
};
double cam_x, cam_y, cam_z, up = 1;
double radius = 50, phi = 90, theta = 90, r_from_disk_center = 10;
double swing_angle = 0, max_swing_angle = 0, swing_angle_limit = 100, axis_tmp = 0, spin_angle = 0, angular_speed = 0;
double disk_center_x, disk_center_y, disk_center_z,
	disk_seat_x, disk_seat_y, disk_seat_z,
	disk_seat_x2, disk_seat_y2, disk_seat_z2;
bool swing = false, spin = false, bgm = true, multiview = false;
int view = 3;

ObjParser *support_block, *support_cylinder, *support_floor, *axis_top, *axis_cylinder, *disk, *disk_torus, *disk_seat;

void init();
void resize(int width, int height);
void light();
void printInstruction();
double deg_to_rad(double deg);
void draw_giant_frisbee();
void draw_3rd();
void draw_1st();
void draw_2nd();
void draw();
void idle();
void mouse(int button, int state, int x, int y);
void keyboard(unsigned char key, int x, int y);
void special_keyboard(int key, int x, int y);
void sub_menu_function(int option);
void main_menu_function(int option);
void add_menu();

void init() {
	glClearColor(1.0f, 1.0f, 1.0f, 0.0f);
	glColor3f(1.0f, 1.0f, 1.0f);
	PlaySound(TEXT("bgm/urban_style.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP | SND_NODEFAULT);
	light();
	printInstruction();

	cubeBoxTexture();

	supportBlockTextureMapping();
	supportCylinderTextureMapping();
	supportFloorTextureMapping();
	axisTopTextureMapping();
	axisCylinderTextureMapping();
	diskTorusTextureMapping();
	diskSeatTextureMapping();
	
	glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
	glEnable(GL_TEXTURE_2D);
	glEnable(GL_DEPTH_TEST);
}

void resize(int width, int height) {
	current_width = width;
	current_height = height;
	glViewport(0, 0, width, height);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(45, (float)width / (float)height, 1, 500);
	glMatrixMode(GL_MODELVIEW);
}

void light() {
	GLfloat light_ambient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
	GLfloat light_diffuse[] = { 1.0f, 1.0f, 1.0f, 1.0f };
	GLfloat	light_specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
	glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
	glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);

	GLfloat ambient_material[] = { 0.2f, 0.2f, 0.2f, 1.0f };
	GLfloat diffuse_material[] = { 1.0f, 1.0f, 1.0f, 1.0f };
	GLfloat specular_material[] = { 1.0f, 1.0f, 1.0f, 1.0f };
	glMaterialfv(GL_FRONT, GL_AMBIENT, ambient_material);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, diffuse_material);
	glMaterialfv(GL_FRONT, GL_SPECULAR, specular_material);
	glMaterialf(GL_FRONT, GL_SHININESS, 64);

	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);

	glEnable(GL_COLOR_MATERIAL);
	glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
}

void printInstruction() {
	printf("<key instruction>\n");
	printf("right mouse button : select background/quit program\n");
	printf("scroll up/down : zoom in/out\n");
	printf("←→↑↓ : camera angle\n");
	printf("s : start/stop swinging\n");
	printf("d : start/stop spinning\n");
	printf("v : 3rd/1st/2nd person view\n");
	printf("b : bgm on/off\n");
	printf("m : multi-view mode on/off\n");
	printf("F5 : initialize setting\n\n");
}

double deg_to_rad(double deg) {
	return deg * (M_PI / 180);
}

void draw_giant_frisbee() {
	glColor3f(1, 1, 1);

	//지지대
	draw_texture_object(support_block, textureSupportBlock);
	draw_texture_object(support_cylinder, textureSupportCylinder);
	glPushMatrix();
	glMultMatrixf(xy_trans);
	draw_texture_object(support_cylinder, textureSupportCylinder);
	glPopMatrix();
	glPushMatrix();
	glRotatef(180, 0, 1, 0);
	draw_texture_object(support_cylinder, textureSupportCylinder);
	glMultMatrixf(xy_trans);
	draw_texture_object(support_cylinder, textureSupportCylinder);
	glPopMatrix();
	draw_texture_object(support_floor, textureSupportFloor);

	//회전축
	glTranslatef(0, 10, 0);
	glRotatef(swing_angle, 1, 0, 0);
	glTranslatef(0, -10, 0);
	draw_texture_object(axis_top, textureAxisTop);
	draw_texture_object(axis_cylinder, textureAxisCylinder);

	//원판 및 좌석
	glRotatef(spin_angle, 0, 1, 0);
	glTranslatef(0, -7.5, 0);
	draw_texture_object(disk_torus, textureDiskTorus);
	draw_texture_object(disk_seat, textureDiskSeat);

	glFlush();
}

void draw_3rd() {
	glViewport(0, 0, current_width / 2, current_height);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	gluLookAt(cam_x, cam_y, cam_z, 0, 0, 0, 0, up, 0);
	draw_cubeBox();
	glDisable(GL_TEXTURE_GEN_S);
	glDisable(GL_TEXTURE_GEN_T);
	glDisable(GL_TEXTURE_GEN_R);
	glDisable(GL_TEXTURE_CUBE_MAP);
	draw_giant_frisbee();
}

void draw_1st() {
	glViewport(current_width / 2, current_height / 2, current_width / 2, current_height / 2);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	disk_center_x = 0;
	disk_center_y = 10 - 17 * cos(deg_to_rad(swing_angle));
	disk_center_z = -17 * sin(deg_to_rad(swing_angle));

	disk_seat_x = 0;
	disk_seat_y = 10 - 17 * cos(deg_to_rad(swing_angle)) + 5 * sin(deg_to_rad(swing_angle));
	disk_seat_z = -17 * sin(deg_to_rad(swing_angle)) - 5 * cos(deg_to_rad(swing_angle));

	disk_seat_x2 = disk_seat_x - 5 * sin(deg_to_rad(spin_angle));
	disk_seat_y2 = disk_seat_y - 5 * sin(deg_to_rad(swing_angle))*(1 - cos(deg_to_rad(spin_angle)));
	disk_seat_z2 = disk_seat_z + 5 * cos(deg_to_rad(swing_angle))*(1 - cos(deg_to_rad(spin_angle)));

	gluLookAt(disk_seat_x2, disk_seat_y2, disk_seat_z2,
		2 * disk_seat_x2 - disk_center_x, 2 * disk_seat_y2 - disk_center_y, 2 * disk_seat_z2 - disk_center_z,
		0, cos(deg_to_rad(swing_angle)), sin(deg_to_rad(swing_angle)));

	draw_cubeBox();
	glDisable(GL_TEXTURE_GEN_S);
	glDisable(GL_TEXTURE_GEN_T);
	glDisable(GL_TEXTURE_GEN_R);
	glDisable(GL_TEXTURE_CUBE_MAP);
	draw_giant_frisbee();
}

void draw_2nd() {
	glViewport(current_width / 2, 0, current_width / 2, current_height / 2);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	disk_center_x = 0;
	disk_center_y = 10 - 17 * cos(deg_to_rad(swing_angle));
	disk_center_z = -17 * sin(deg_to_rad(swing_angle));

	disk_seat_x = 0;
	disk_seat_y = 10 - 17 * cos(deg_to_rad(swing_angle)) + r_from_disk_center * sin(deg_to_rad(swing_angle));
	disk_seat_z = -17 * sin(deg_to_rad(swing_angle)) - r_from_disk_center * cos(deg_to_rad(swing_angle));

	disk_seat_x2 = disk_seat_x - r_from_disk_center * sin(deg_to_rad(spin_angle));
	disk_seat_y2 = disk_seat_y - r_from_disk_center * sin(deg_to_rad(swing_angle))*(1 - cos(deg_to_rad(spin_angle)));
	disk_seat_z2 = disk_seat_z + r_from_disk_center * cos(deg_to_rad(swing_angle))*(1 - cos(deg_to_rad(spin_angle)));

	gluLookAt(disk_seat_x2, disk_seat_y2, disk_seat_z2,
		disk_center_x, disk_center_y, disk_center_z,
		0, cos(deg_to_rad(swing_angle)), sin(deg_to_rad(swing_angle)));

	draw_cubeBox();
	glDisable(GL_TEXTURE_GEN_S);
	glDisable(GL_TEXTURE_GEN_T);
	glDisable(GL_TEXTURE_GEN_R);
	glDisable(GL_TEXTURE_CUBE_MAP);
	draw_giant_frisbee();
}

void draw() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	cam_x = radius * sin(deg_to_rad(theta)) * sin(deg_to_rad(phi));
	cam_y = radius * cos(deg_to_rad(theta));
	cam_z = radius * sin(deg_to_rad(theta)) * cos(deg_to_rad(phi));
	
	if (!multiview) {
		glViewport(0, 0, current_width, current_height);

		//3인칭 시점
		if (view == 3) {
			gluLookAt(cam_x, cam_y, cam_z, 0, 0, 0, 0, up, 0);
		}

		//1인칭 시점
		if (view == 1) {
			disk_center_x = 0;
			disk_center_y = 10 - 17 * cos(deg_to_rad(swing_angle));
			disk_center_z = -17 * sin(deg_to_rad(swing_angle));

			disk_seat_x = 0;
			disk_seat_y = 10 - 17 * cos(deg_to_rad(swing_angle)) + 5 * sin(deg_to_rad(swing_angle));
			disk_seat_z = -17 * sin(deg_to_rad(swing_angle)) - 5 * cos(deg_to_rad(swing_angle));

			disk_seat_x2 = disk_seat_x - 5 * sin(deg_to_rad(spin_angle));
			disk_seat_y2 = disk_seat_y - 5 * sin(deg_to_rad(swing_angle))*(1 - cos(deg_to_rad(spin_angle)));
			disk_seat_z2 = disk_seat_z + 5 * cos(deg_to_rad(swing_angle))*(1 - cos(deg_to_rad(spin_angle)));

			gluLookAt(disk_seat_x2, disk_seat_y2, disk_seat_z2,
				2 * disk_seat_x2 - disk_center_x, 2 * disk_seat_y2 - disk_center_y, 2 * disk_seat_z2 - disk_center_z,
				0, cos(deg_to_rad(swing_angle)), sin(deg_to_rad(swing_angle)));
		}

		//2인칭 시점
		if (view == 2) {
			disk_center_x = 0;
			disk_center_y = 10 - 17 * cos(deg_to_rad(swing_angle));
			disk_center_z = -17 * sin(deg_to_rad(swing_angle));

			disk_seat_x = 0;
			disk_seat_y = 10 - 17 * cos(deg_to_rad(swing_angle)) + r_from_disk_center * sin(deg_to_rad(swing_angle));
			disk_seat_z = -17 * sin(deg_to_rad(swing_angle)) - r_from_disk_center * cos(deg_to_rad(swing_angle));

			disk_seat_x2 = disk_seat_x - r_from_disk_center * sin(deg_to_rad(spin_angle));
			disk_seat_y2 = disk_seat_y - r_from_disk_center * sin(deg_to_rad(swing_angle))*(1 - cos(deg_to_rad(spin_angle)));
			disk_seat_z2 = disk_seat_z + r_from_disk_center * cos(deg_to_rad(swing_angle))*(1 - cos(deg_to_rad(spin_angle)));

			gluLookAt(disk_seat_x2, disk_seat_y2, disk_seat_z2,
				disk_center_x, disk_center_y, disk_center_z,
				0, cos(deg_to_rad(swing_angle)), sin(deg_to_rad(swing_angle)));
		}

		draw_cubeBox();

		if (view == 3)
			draw_string(GLUT_BITMAP_TIMES_ROMAN_24, "View : 3rd person", -4.8, 4.5, 0, 0, 0);
		if (view == 1)
			draw_string(GLUT_BITMAP_TIMES_ROMAN_24, "View : 1st person", -4.8, 4.5, 0, 0, 0);
		if (view == 2)
			draw_string(GLUT_BITMAP_TIMES_ROMAN_24, "View : 2nd person", -4.8, 4.5, 0, 0, 0);

		if (cubetex == 1)
			draw_string(GLUT_BITMAP_TIMES_ROMAN_24, "Background : Lake", -4.8, 4, 0, 0, 0);
		if (cubetex == 2)
			draw_string(GLUT_BITMAP_TIMES_ROMAN_24, "Background : Park", -4.8, 4, 0, 0, 0);
		if (cubetex == 3)
			draw_string(GLUT_BITMAP_TIMES_ROMAN_24, "Background : City", -4.8, 4, 0, 0, 0);
		if (cubetex == 4)
			draw_string(GLUT_BITMAP_TIMES_ROMAN_24, "Background : Beach", -4.8, 4, 0, 0, 0);
		if (cubetex == 5)
			draw_string(GLUT_BITMAP_TIMES_ROMAN_24, "Background : Snowfield", -4.8, 4, 0, 0, 0);
		if (cubetex == 6)
			draw_string(GLUT_BITMAP_TIMES_ROMAN_24, "Background : Citadella", -4.8, 4, 0, 0, 0);

		glDisable(GL_TEXTURE_GEN_S);
		glDisable(GL_TEXTURE_GEN_T);
		glDisable(GL_TEXTURE_GEN_R);
		glDisable(GL_TEXTURE_CUBE_MAP);

		draw_giant_frisbee();
	}

	else {
		draw_3rd();
		draw_1st();
		draw_2nd();
	}

	glutSwapBuffers();
}

void idle() {
	if (swing) {
		if (max_swing_angle > swing_angle_limit) max_swing_angle = swing_angle_limit;
		swing_angle = max_swing_angle * sin(deg_to_rad(axis_tmp));
		axis_tmp += 0.4;
		max_swing_angle += 0.03;
	}
	else {
		if (max_swing_angle != 0) axis_tmp += 0.4;
		else axis_tmp = 0;
		max_swing_angle -= 0.03;
		if (max_swing_angle < 0) max_swing_angle = 0;
		swing_angle = max_swing_angle * sin(deg_to_rad(axis_tmp));
	}
	if (spin) {
		angular_speed += 0.0005;
		if (angular_speed > 0.5) angular_speed = 0.5;
		spin_angle += angular_speed;
	}
	else {
		angular_speed -= 0.0005;
		if (angular_speed < 0) angular_speed = 0;
		spin_angle += angular_speed;
	}
	glutPostRedisplay();
}

void mouse(int button, int state, int x, int y) {
	if (!multiview && button == 3 && state == GLUT_DOWN) {
		if (view == 3) {
			radius -= 1;
			if (radius <= 5) radius = 5;
			printf("Zoom in (r : %d)\n", (int)radius);
		}
		if (view == 2) {
			r_from_disk_center -= 1;
			if (r_from_disk_center <= 5) r_from_disk_center = 5;
			printf("Zoom in (r from disk center : %d)\n", (int)r_from_disk_center);
		}
	}
	if (!multiview && button == 4 && state == GLUT_DOWN) {
		if (view == 3) {
			radius += 1;
			if (radius >= 100) radius = 100;
			printf("Zoom out (r : %d)\n", (int)radius);
		}
		if (view == 2) {
			r_from_disk_center += 1;
			if (r_from_disk_center >= 30) r_from_disk_center = 30;
			printf("Zoom out (r from disk center : %d)\n", (int)r_from_disk_center);
		}
	}
	glutPostRedisplay();
}

void keyboard(unsigned char key, int x, int y) {
	switch (key) {
	case 's':
		swing = !swing;
		if (swing)
			printf("Start swinging\n");
		else
			printf("Stop swinging\n");
		break;
	case 'd':
		spin = !spin;
		if (spin)
			printf("Start spinning\n");
		else
			printf("Stop spinning\n");
		break;
	case 'v':
		if (!multiview) {
			if (view == 3) {
				view = 1;
				printf("1st person view\n");
			}
			else if (view == 1) {
				view = 2;
				printf("2nd person view\n");
			}
			else if (view == 2) {
				view = 3;
				printf("3rd person view\n");
			}
		}
		break;
	case 'b':
		bgm = !bgm;
		if (bgm) {
			PlaySound(TEXT("bgm/urban_style.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP | SND_NODEFAULT);
			printf("BGM on\n");
		}
		else {
			PlaySound(NULL, 0, 0);
			printf("BGM off\n");
		}
		break;
	case 'm':
		multiview = !multiview;
		if (multiview) {
			printf("Multi-View mode on\n");
		}
		else {
			printf("Multi-View mode off\n");
		}
		break;
	}
	glutPostRedisplay();
}

void special_keyboard(int key, int x, int y) {
	switch (key) {
	case GLUT_KEY_LEFT:
		if (!multiview && view == 3) {
			phi -= 5;
		}
		break;
	case GLUT_KEY_RIGHT:
		if (!multiview && view == 3) {
			phi += 5;
		}
		break;
	case GLUT_KEY_UP:
		if (!multiview && view == 3) {
			if (theta - 5 > 0)
				theta -= 5;
		}
		break;
	case GLUT_KEY_DOWN:
		if (!multiview && view == 3) {
			if (theta + 5 <= 100)
				theta += 5;
		}
		break;
	case GLUT_KEY_F5:
		printf("Initialize setting\n");
		radius = 50;
		phi = 90;
		theta = 90;
		r_from_disk_center = 10;
		swing_angle = 0;
		max_swing_angle = 0;
		swing_angle_limit = 100;
		axis_tmp = 0;
		spin_angle = 0;
		angular_speed = 0;
		swing = false;
		spin = false;
		bgm = true;
		PlaySound(TEXT("bgm/urban_style.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP | SND_NODEFAULT);
		multiview = false;
		cubetex = 1;
		cubeBoxTexture();
		view = 3;
		break;
	}

	if (phi >= 360) phi -= 360;
	if (phi < 0) phi += 360;

	if (!multiview && view == 3)
		printf("r : %d, φ : %d, θ : %d\n", (int)radius, (int)phi, (int)theta);

	glutPostRedisplay();
}

void sub_menu_function(int option) {
	switch (option) {
	case 1:
		cubetex = 1;
		cubeBoxTexture();
		printf("Background : Lake\n");
		break;
	case 2:
		cubetex = 2;
		cubeBoxTexture();
		printf("Background : Park\n");
		break;
	case 3:
		cubetex = 3;
		cubeBoxTexture();
		printf("Background : City\n");
		break;
	case 4:
		cubetex = 4;
		cubeBoxTexture();
		printf("Background : Beach\n");
		break;
	case 5:
		cubetex = 5;
		cubeBoxTexture();
		printf("Background : Snowfield\n");
		break;
	case 6:
		cubetex = 6;
		cubeBoxTexture();
		printf("Background : Citadella\n");
		break;
	}
}

void main_menu_function(int option) {
	switch (option) {
	case 999:
		printf("Quit program\n");
		exit(0);
		break;
	}
}

void add_menu() {
	int submenu;
	submenu = glutCreateMenu(sub_menu_function);
	glutAddMenuEntry("Lake", 1);
	glutAddMenuEntry("Park", 2);
	glutAddMenuEntry("City", 3);
	glutAddMenuEntry("Beach", 4);
	glutAddMenuEntry("Snowfield", 5);
	glutAddMenuEntry("Citadella", 6);

	glutCreateMenu(main_menu_function);
	glutAddSubMenu("Background", submenu);
	glutAddMenuEntry("Quit", 999);
	glutAttachMenu(GLUT_RIGHT_BUTTON);
}

int main(int argc, char** argv) {
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowSize(1280, 720);
	glutInitWindowPosition(500, 100);
	glutCreateWindow("12151638 한지용");
	init();

	add_menu();

	support_block = new ObjParser("object/support_block.obj");
	support_cylinder = new ObjParser("object/support_cylinder.obj");
	support_floor = new ObjParser("object/support_floor.obj");
	axis_top = new ObjParser("object/axis_top.obj");
	axis_cylinder = new ObjParser("object/axis_cylinder.obj");
	disk_torus = new ObjParser("object/disk_torus.obj");
	disk_seat = new ObjParser("object/disk_seat.obj");
	
	glutReshapeFunc(resize);
	glutDisplayFunc(draw);
	glutMouseFunc(mouse);
	glutKeyboardFunc(keyboard);
	glutSpecialFunc(special_keyboard);
	glutIdleFunc(idle);

	glutMainLoop();

	return 0;
}