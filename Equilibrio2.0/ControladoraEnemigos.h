#pragma once
//#include"Bala.h"
#include "Androide.h"
#include "Protagonista.h"
using namespace System::Windows::Forms;
#include<vector>

class Controlador
{
private:
	//std::vector<Bala*>arrB;
	std::vector < Androide*> arrA;
	int numeroE;
public:
	Controlador()
	{
		numeroE = rand() % 9 + 8;
	}

	~Controlador()
	{
		//for (auto b : arrB) delete b;
		for (auto a : arrA)delete a;
	}
	void crearEnemigos(int w_androide, int h_androide) {
		for (int i = 0; i < numeroE; i++) {
			Androide* e = new Androide(w_androide, h_androide, rand() % 2);
			arrA.push_back(e);
		}
	}
	//void addBala(Bala* b) {
	//	arrB.push_back(b);
	//}
	void dibujarTodo(Graphics^ gr, Bitmap^ bmpAndroide) {

		for (int i = 0; i < arrA.size(); i++)

			if (arrA[i]->getVida() > 0) {
				arrA[i]->Dibujar(gr, bmpAndroide);
			}
		//for (auto e : arrE)e->Dibujar(gr, bmpEnemigo);

		//for (int i = 0; i < arrB.size(); i++)
		//	arrB[i]->dibujar(gr, bmpBala);
	}
	void moverTodo(Graphics^ gr) {

			for (auto a : arrA) {
				if (a->getVida() > 0) {
					a->Mover(gr);
				}
			}

		//for (auto b : arrB) {
		//	b->mover(gr);
		//}
	}
	void verificarColision(Graphics^ gr, Protagonista* player) {
		


		//si las balas llegan a los extremos del formulario
		//for (auto b : arrB) {
		//	if (b->getX() <= 0 || b->getX() >= gr->VisibleClipBounds.Right ||
		//		b->getY() <= 0 || b->getY() >= gr->VisibleClipBounds.Bottom) {
		//		b->setVisibilidad(false);
		//	}
		//}
		//colision de la bala con el enemigo
		//for (auto e : arrE) {
		//	for (auto b : arrB) {
		//		if (e->getRectangle().IntersectsWith(b->getRectangle())) {
		//			e->setVisibildad(false);
		//			b->setVisibilidad(false);
		//		}
		//	}
		//}
		//borramos la balas que se han utilizado, borarr de taras hacia adelante
		//for (int i = arrB.size() - 1; i >= 0; i--) {
		//	if (!arrB[i]->getVisibilidas()) {//ya no es visible la bala
		//		delete arrB[i];
		//		arrB.erase(arrB.begin() + i);
		//	}
		//}
		//borranos enemigos que ya han sido disparados
		/*for (int i = arrE.size() - 1; i >= 0; i--) {
			if (!arrE[i]->getVisibilidad()) {
				delete arrE[i];
				arrE.erase(arrE.begin() + i);
			}
		}*/
		//jugador enemigos
		for (auto e : arrA) {
			if (e->getVida() > 0) {
				Rectangle zoom = Rectangle(e->getX(), e->getY(), e->getW() * 0.4, e->getH() * 0.4);
				if (zoom.IntersectsWith(player->getColision())) {
					player->recibirDanio(2);
					e->setVida(e->getVida() - player->getDanio());
				}
			}
		}

	}
};
