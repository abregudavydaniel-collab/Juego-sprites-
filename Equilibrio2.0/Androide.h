#pragma once
#include "Enemigo.h"
using namespace System;
using namespace System::Drawing;
class Androide :Enemigo
{
private:
	int x, y, dx, dy;
	char direccion;
	int vida = 50;
public:
	Androide(int w, int h, int d) : Enemigo(w, h), direccion(d), dx(20), dy(20), x(rand() % 900), y(rand() % 200)
	{
	}
	void Dibujar(Graphics^ gr, Bitmap^ bmp) override {
		Rectangle seccionMostrar = Rectangle(indiceW * W, indiceH * H, W, H);
		Rectangle zoom = Rectangle(x, y, W * 0.4, H * 0.4); //proximamaente añade el get colision con el parametro *0.4
		gr->DrawImage(bmp, zoom, seccionMostrar, GraphicsUnit::Pixel);
	}
	void Mover(Graphics^ gr) override {
		if (direccion == 1) {//los enemigos se mueven de izquierda a derecha y viciversa
			if (x + W + dx > gr->VisibleClipBounds.Width || x + dx < 0)dx *= -1;
			if (dx > 0)indiceH = 2;	else indiceH = 1;
			//movimiento
			x += dx;
		}
		else {
			if (y + H + dy > gr->VisibleClipBounds.Height || y + dy < 0)dy *= -1;
			if (dy > 0)indiceH = 0; else indiceH = 3;
			//movimiento vertical
			y += dy;
		}
		indiceW++;
		if (indiceW > 3)indiceW = 0;
	}
	// --- Setters ---
	void setX(int valor) { x = valor; }
	void setY(int valor) { y = valor; }
	void setDX(int valor) { dx = valor; }
	void setDY(int valor) { dy = valor; }
	void setDireccion(char valor) { direccion = valor; }
	void setVida(int valor) { vida = valor; }

	// --- Getters ---
	int getX() const { return x; }
	int getY() const { return y; }
	int getDX() const { return dx; }
	int getDY() const { return dy; }
	char getDireccion() const { return direccion; }
	int getVida() const { return vida; }
	int getW() { return this->W; }
	int getH() { return this->H; }
};