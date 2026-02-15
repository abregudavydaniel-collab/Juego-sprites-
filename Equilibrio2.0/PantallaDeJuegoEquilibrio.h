#pragma once
#include "Protagonista.h"
#include "Portal.h"
#include "FuenteEnergia.h"
#include "ArbolManzana.h"
#include "Roca.h"
#include "RocaHibrida.h"
#include "Cartel.h"
#include "Sans.h"
#include "Objetos.h"
#include <iostream>
#include "ControladoraEnemigos.h"

namespace Equilibrio20 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Resumen de PantallaDeJuegoEquilibrio
	/// </summary>
	public ref class PantallaDeJuegoEquilibrio : public System::Windows::Forms::Form
	{
	public:
		PantallaDeJuegoEquilibrio(void)
		{
			InitializeComponent();
			//
			//TODO: agregar código de constructor aquí
			//
			//BUFFER y Lienzo
			gr = this->CreateGraphics();
			buffer = BufferedGraphicsManager::Current->Allocate(gr, ClientRectangle);
			 
			//MUNDOS
			bmp_mundo_humano = gcnew Bitmap("Imagenes\\MundoHumano.png");
			bmp_mundo_ia = gcnew Bitmap("Imagenes\\MundoIA.png");
			bmp_mundo_hibrido = gcnew Bitmap("Imagenes\\MundoHibrido.png");
			//
			//PASILLOS
			bmp_pasillo_inicio = gcnew Bitmap("Imagenes\\PasilloInicio.png");
			bmp_pasillo_humano = gcnew Bitmap("Imagenes\\PasilloHumano.png");
			bmp_pasillo_ia = gcnew Bitmap("Imagenes\\PasilloIA.png");
			bmp_pasillo_hibrido = gcnew Bitmap("Imagenes\\PasilloHibrido.png");
			//
			//Protagonista
			bmp_protagonista_normal = gcnew Bitmap("Imagenes\\ProtagonistaNormal.png");
			bmp_protagonista_hacha = gcnew Bitmap("Imagenes\\ProtagonistaHacha.png");
			bmp_protagonista_objeto_ganador = gcnew Bitmap("Imagenes\\ProtagonistaObjetoGanador.png");

			player = new Protagonista(550, 320, bmp_protagonista_normal);
			//
			//Portales
			bmp_portal = gcnew Bitmap("Imagenes\\Portal.png");
			portal_pasillo_inicio_a_pasillo_hibrido = new Portal(bmp_portal, 10, 300, 1040, 300);
			portal_pasillo_inicio_a_mundo_humano = new Portal(bmp_portal, 1040, 300, 100, 250);

			portal_mundo_humano_a_pasillo_inicio = new Portal(bmp_portal, 10, 250, 1040, 300);
			portal_mundo_humano_a_pasillo_humano = new Portal(bmp_portal, 1040, 280, 10, 250);

			portal_pasillo_humano_a_mundo_humano = new Portal(bmp_portal, 10, 250, 1040, 280);
			portal_pasillo_humano_a_mundo_ia = new Portal(bmp_portal, 1040, 250, 10, 240);

			portal_mundo_ia_a_pasillo_humano = new Portal(bmp_portal, 10, 240, 1040, 250);
			portal_mundo_ia_a_pasillo_ia = new Portal(bmp_portal, 1040, 450, 10, 300);

			portal_pasillo_ia_a_mundo_ia = new Portal(bmp_portal, 10, 300, 1040, 450);
			portal_pasillo_ia_a_mundo_hibrido = new Portal(bmp_portal, 1040, 300, 10, 250);

			portal_mundo_hibrido_a_pasillo_ia = new Portal(bmp_portal, 10, 250, 1040, 300);
			portal_mundo_hibrido_a_pasillo_hibrido = new Portal(bmp_portal, 1040, 250, 10, 300);
			
			portal_pasillo_hibrido_a_mundo_hibrido = new Portal(bmp_portal, 10, 300, 1040, 250);
			portal_pasillo_hibrido_a_pasillo_inicio = new Portal(bmp_portal, 1040, 300, 10, 300);
			//
			//Estructuras
			bmp_fuente_energia = gcnew Bitmap("Imagenes\\FuenteEnergia.png");
			fuenteenergia1 = new FuenteEnergia(550, 40, bmp_fuente_energia);
			fuenteenergia2 = new FuenteEnergia(530, 315, bmp_fuente_energia);
			fuenteenergia3 = new FuenteEnergia(140, 580, bmp_fuente_energia);

			bmp_arbol_manzana = gcnew Bitmap("Imagenes\\ArbolManzana.png");
			arbolmanzana1 = new ArbolManzana(570, 170, bmp_arbol_manzana);
			arbolmanzana2 = new ArbolManzana(400, 80, bmp_arbol_manzana);
			arbolmanzana3 = new ArbolManzana(700, 400, bmp_arbol_manzana);

			arbolmanzana4 = new ArbolManzana(570, 165, bmp_arbol_manzana);
		    
			bmp_roca = gcnew Bitmap("Imagenes\\Roca.png");
			bmp_roca_hibrida = gcnew Bitmap("Imagenes\\RocaHibrida.png");;
			bmp_cartel = gcnew Bitmap("Imagenes\\Cartel.png");;

			roca1 = new Roca("soy una roca", 970, 210, bmp_roca);
			rocahibrida1 = new RocaHibrida("soy una oca bipibapa", 197, 145, bmp_roca_hibrida);

			cartel1 = new Cartel("Si a casa quieres regresar el equilibrio debes alcanzar", 550, 500, bmp_cartel);
			cartel2 = new Cartel("cartel2", 490, 240, bmp_cartel);
			cartel3 = new Cartel("cartel3", 314, 479, bmp_cartel);
			cartel4 = new Cartel("cartel4", 714, 446, bmp_cartel);

			cartel5 = new Cartel("cartel5", 263, 188, bmp_cartel);
			cartel6 = new Cartel("cartel5", 830, 496, bmp_cartel);
			cartel7 = new Cartel("cartel5", 683, 133, bmp_cartel);

			cartel8 = new Cartel("cartel5", 801, 455, bmp_cartel);
			cartel9 = new Cartel("cartel5", 761, 233, bmp_cartel);
			cartel10 = new Cartel("cartel5", 139, 594, bmp_cartel);
			//
			//Sans
			bmp_sans = gcnew Bitmap("Imagenes\\Sans.png");
			sans1 = new Sans("eeeeeee", 989, 316, bmp_sans);
			sans2 = new Sans("1e", 566, 259, bmp_sans);
			sans3 = new Sans("eeeeeee", 1012, 311, bmp_sans);
			sans4 = new Sans("2e", 586, 299, bmp_sans);
			sans5 = new Sans("eeeeeee", 998, 260, bmp_sans);
			sans6 = new Sans("3e", 586, 310, bmp_sans);
			sans7 = new Sans("eeeeeee", 1015, 262, bmp_sans);
			//
			//npcs 
			bmp_cerebot = gcnew Bitmap("Imagenes\\Cerebot.png");
			bmp_cocinero = gcnew Bitmap("Imagenes\\Cocinero.png");
			bmp_metalpou = gcnew Bitmap("Imagenes\\MetalPou.png");
			bmp_perreneitor = gcnew Bitmap("Imagenes\\Perreneitor.png");
			bmp_presidentehumano = gcnew Bitmap("Imagenes\\PresidenteHumano.png");
			bmp_presidentehibrido = gcnew Bitmap("Imagenes\\PresidenteHibrido.png");
			cerebot1 = new NPC(775, 590, "m", bmp_cerebot);
			cocinero1 = new NPC(525, 515, "m", bmp_cocinero);
			metalpou1 = new NPC(548, 527, "m", bmp_metalpou);
			perreneitor1 = new NPC(272, 580, "m", bmp_perreneitor);
			presidentehumano1 = new NPC(254, 170, "m", bmp_presidentehumano);
			presidentehibrido1 = new NPC(312, 184, "m", bmp_presidentehibrido);
			//tecla e del portal
			ep = Keys::L;

			//objetos
			bmp_objetoganador = gcnew Bitmap("Imagenes\\ObjetoGanador.png");
			bmp_hacha = gcnew Bitmap("Imagenes\\Hacha.png");
			objetoganador = new Objetos(883, 616, bmp_objetoganador);
			hacha = new Objetos(532, 312, bmp_hacha);
			
			//andoir
			androides = gcnew Bitmap("Imagenes\\Androide.png");
			arrE = new Controlador();
			arrE->crearEnemigos(androides->Width / 4, androides->Height / 4);



			gameOverMostrado = false;

		}

	protected:
		/// <summary>
		/// Limpiar los recursos que se estén usando.
		/// </summary>
		~PantallaDeJuegoEquilibrio()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		/// <summary>
		/// Variable del diseñador necesaria.
		/// </summary>
		/// BUFFER
		/// 
		bool gameOverMostrado;

		Graphics^ gr;
		BufferedGraphics^ buffer;

		/// MUNDOS
		Bitmap^ bmp_mundo_humano;
		Bitmap^ bmp_mundo_ia;
		Bitmap^ bmp_mundo_hibrido;
		
		///PASILLOS
		Bitmap^ bmp_pasillo_inicio;
		Bitmap^ bmp_pasillo_humano;
		Bitmap^ bmp_pasillo_ia;
		Bitmap^ bmp_pasillo_hibrido;

		///Personaje
		Bitmap^ bmp_protagonista_normal;
		Bitmap^ bmp_protagonista_hacha;
		Bitmap^ bmp_protagonista_objeto_ganador;
		Protagonista* player;

		///Portales
		Bitmap^ bmp_portal;

		Portal* portal_pasillo_inicio_a_mundo_humano;
        Portal* portal_mundo_humano_a_pasillo_inicio;

		Portal* portal_mundo_humano_a_pasillo_humano;
		Portal* portal_pasillo_humano_a_mundo_humano;

		Portal* portal_pasillo_humano_a_mundo_ia;
		Portal* portal_mundo_ia_a_pasillo_humano;

		Portal* portal_mundo_ia_a_pasillo_ia;
		Portal* portal_pasillo_ia_a_mundo_ia;

		Portal* portal_pasillo_ia_a_mundo_hibrido;
		Portal* portal_mundo_hibrido_a_pasillo_ia;

		Portal* portal_mundo_hibrido_a_pasillo_hibrido;
		Portal* portal_pasillo_hibrido_a_mundo_hibrido;

		Portal* portal_pasillo_hibrido_a_pasillo_inicio;
		Portal* portal_pasillo_inicio_a_pasillo_hibrido;

		//Estructuras
		Bitmap^ bmp_fuente_energia;
		FuenteEnergia* fuenteenergia1;
		FuenteEnergia* fuenteenergia2;
		FuenteEnergia* fuenteenergia3;

		Bitmap^ bmp_arbol_manzana;
		ArbolManzana* arbolmanzana1;
		ArbolManzana* arbolmanzana2;
		ArbolManzana* arbolmanzana3;

		ArbolManzana* arbolmanzana4;

		Bitmap^ bmp_roca;
		Bitmap^ bmp_roca_hibrida;
		Bitmap^ bmp_cartel;

		Roca* roca1;
		RocaHibrida* rocahibrida1;

		Cartel* cartel1;
		Cartel* cartel2;
		Cartel* cartel3;
		Cartel* cartel4;
		Cartel* cartel5;
		Cartel* cartel6;
		Cartel* cartel7;
		Cartel* cartel8;
		Cartel* cartel9;
		Cartel* cartel10;

		//Sans
		Bitmap^ bmp_sans;
		Sans* sans1;
		Sans* sans2;
		Sans* sans3;
		Sans* sans4;
		Sans* sans5;
		Sans* sans6;
		Sans* sans7;
		//personajes
		Bitmap^ bmp_cerebot;
		Bitmap^ bmp_cocinero;
		Bitmap^ bmp_metalpou;
		Bitmap^ bmp_perreneitor;
		Bitmap^ bmp_presidentehumano;
		Bitmap^ bmp_presidentehibrido;
		NPC* cerebot1;
		NPC* cocinero1;
		NPC* metalpou1;
		NPC* perreneitor1;
		NPC* presidentehumano1;
		NPC* presidentehibrido1;

		//tecla e para portales
		Keys ep;

		//objetos
		Bitmap^ bmp_objetoganador;
		Bitmap^ bmp_hacha;
		Objetos* objetoganador;
		Objetos* hacha;

		//ector enemigos androide
		Bitmap^ androides;
		Controlador* arrE;

	private: System::Windows::Forms::Timer^ tmr_mundo_humano;
	private: System::Windows::Forms::Timer^ tmr_mundo_ia;


	private: System::Windows::Forms::Timer^ tmr_pasillo_ia;
	private: System::Windows::Forms::Timer^ tmr_pasillo_hibrido;
	private: System::Windows::Forms::Timer^ tmr_pasillo_inicio;
private: System::Windows::Forms::ProgressBar^ progressBarVida;
private: System::Windows::Forms::Timer^ tmr_vida;
private: System::Windows::Forms::Label^ lbl_mensajes;
private: System::Windows::Forms::Timer^ tmr_mundo_hibrido;
private: System::Windows::Forms::Timer^ tmr_pasillo_humano;
private: System::Windows::Forms::Label^ lbl_texto;




	private: System::ComponentModel::IContainer^ components;



#pragma region Windows Form Designer generated code
		/// <summary>
		/// Método necesario para admitir el Diseñador. No se puede modificar
		/// el contenido de este método con el editor de código.
		/// </summary>
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			this->tmr_mundo_humano = (gcnew System::Windows::Forms::Timer(this->components));
			this->tmr_mundo_ia = (gcnew System::Windows::Forms::Timer(this->components));
			this->tmr_mundo_hibrido = (gcnew System::Windows::Forms::Timer(this->components));
			this->tmr_pasillo_humano = (gcnew System::Windows::Forms::Timer(this->components));
			this->tmr_pasillo_ia = (gcnew System::Windows::Forms::Timer(this->components));
			this->tmr_pasillo_hibrido = (gcnew System::Windows::Forms::Timer(this->components));
			this->tmr_pasillo_inicio = (gcnew System::Windows::Forms::Timer(this->components));
			this->progressBarVida = (gcnew System::Windows::Forms::ProgressBar());
			this->tmr_vida = (gcnew System::Windows::Forms::Timer(this->components));
			this->lbl_mensajes = (gcnew System::Windows::Forms::Label());
			this->lbl_texto = (gcnew System::Windows::Forms::Label());
			this->SuspendLayout();
			// 
			// tmr_mundo_humano
			// 
			this->tmr_mundo_humano->Tick += gcnew System::EventHandler(this, &PantallaDeJuegoEquilibrio::tmr_mundo_humano_Tick);
			// 
			// tmr_mundo_ia
			// 
			this->tmr_mundo_ia->Tick += gcnew System::EventHandler(this, &PantallaDeJuegoEquilibrio::tmr_mundo_ia_Tick);
			// 
			// tmr_mundo_hibrido
			// 
			this->tmr_mundo_hibrido->Tick += gcnew System::EventHandler(this, &PantallaDeJuegoEquilibrio::tmr_mundo_hibrido_Tick);
			// 
			// tmr_pasillo_humano
			// 
			this->tmr_pasillo_humano->Tick += gcnew System::EventHandler(this, &PantallaDeJuegoEquilibrio::tmr_pasillo_humano_Tick);
			// 
			// tmr_pasillo_ia
			// 
			this->tmr_pasillo_ia->Tick += gcnew System::EventHandler(this, &PantallaDeJuegoEquilibrio::tmr_pasillo_ia_Tick);
			// 
			// tmr_pasillo_hibrido
			// 
			this->tmr_pasillo_hibrido->Tick += gcnew System::EventHandler(this, &PantallaDeJuegoEquilibrio::tmr_pasillo_hibrido_Tick);
			// 
			// tmr_pasillo_inicio
			// 
			this->tmr_pasillo_inicio->Enabled = true;
			this->tmr_pasillo_inicio->Tick += gcnew System::EventHandler(this, &PantallaDeJuegoEquilibrio::tmr_pasillo_inicio_Tick);
			// 
			// progressBarVida
			// 
			this->progressBarVida->Location = System::Drawing::Point(529, 812);
			this->progressBarVida->Name = L"progressBarVida";
			this->progressBarVida->Size = System::Drawing::Size(551, 23);
			this->progressBarVida->Style = System::Windows::Forms::ProgressBarStyle::Continuous;
			this->progressBarVida->TabIndex = 0;
			this->progressBarVida->Value = 100;
			// 
			// tmr_vida
			// 
			this->tmr_vida->Enabled = true;
			this->tmr_vida->Tick += gcnew System::EventHandler(this, &PantallaDeJuegoEquilibrio::tmr_vida_Tick);
			// 
			// lbl_mensajes
			// 
			this->lbl_mensajes->AutoSize = true;
			this->lbl_mensajes->Location = System::Drawing::Point(589, 542);
			this->lbl_mensajes->Name = L"lbl_mensajes";
			this->lbl_mensajes->Size = System::Drawing::Size(16, 16);
			this->lbl_mensajes->TabIndex = 1;
			this->lbl_mensajes->Text = L"...";
			this->lbl_mensajes->Visible = false;
			// 
			// lbl_texto
			// 
			this->lbl_texto->AutoSize = true;
			this->lbl_texto->Location = System::Drawing::Point(1, 812);
			this->lbl_texto->Name = L"lbl_texto";
			this->lbl_texto->Size = System::Drawing::Size(443, 16);
			this->lbl_texto->TabIndex = 2;
			this->lbl_texto->Text = L"Teclas Inventario 1,2,3  Moverse con flechas e Interactuar/ Recoger con E\r\n";
			// 
			// PantallaDeJuegoEquilibrio
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1536, 1024);
			this->Controls->Add(this->lbl_texto);
			this->Controls->Add(this->lbl_mensajes);
			this->Controls->Add(this->progressBarVida);
			this->Name = L"PantallaDeJuegoEquilibrio";
			this->Text = L"PantallaDeJuegoEquilibrio";
			this->Load += gcnew System::EventHandler(this, &PantallaDeJuegoEquilibrio::PantallaDeJuegoEquilibrio_Load);
			this->KeyDown += gcnew System::Windows::Forms::KeyEventHandler(this, &PantallaDeJuegoEquilibrio::PantallaDeJuegoEquilibrio_KeyDown);
			this->MouseClick += gcnew System::Windows::Forms::MouseEventHandler(this, &PantallaDeJuegoEquilibrio::PantallaDeJuegoEquilibrio_MouseClick);
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void PantallaDeJuegoEquilibrio_Load(System::Object^ sender, System::EventArgs^ e) {
	}
	private: System::Void PantallaDeJuegoEquilibrio_KeyDown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e) {
		player->mover(buffer->Graphics, e->KeyCode);
		player->setEstilo(e->KeyCode);
		this->ep = e->KeyCode;
		if(e->KeyCode == Keys::D)player->recibirDanio(10);
		

	}
		   //Pasillo Inicio
	private: System::Void tmr_pasillo_inicio_Tick(System::Object^ sender, System::EventArgs^ e) {
		//fondo
		buffer->Graphics->DrawImage(bmp_pasillo_inicio, 0, 0, this->ClientRectangle.Width, this->ClientRectangle.Height);
		
		//mostrar
		/*portal_pasillo_inicio_a_pasillo_hibrido->mostrar(buffer->Graphics, bmp_portal);*/
		portal_pasillo_inicio_a_mundo_humano->mostrar(buffer->Graphics, bmp_portal);
		player->mostrar(buffer->Graphics, bmp_protagonista_normal,bmp_protagonista_hacha,bmp_protagonista_objeto_ganador);
		cartel1->mostrar(buffer->Graphics, bmp_cartel);
		
		if (sans1->getSansVisible()) {
			sans1->mostrar(buffer->Graphics, bmp_sans);
			sans1->colision(player, this);
			ep = sans1->darmensaje(ep, player, lbl_mensajes, this);
		}

		//mover
	/*	portal_pasillo_inicio_a_pasillo_hibrido->mover();*/
		portal_pasillo_inicio_a_mundo_humano->mover();

		//render
		buffer->Render();

		//tp portal
		if (ep == Keys::E) {
			/*if (portal_pasillo_inicio_a_pasillo_hibrido->Teletransportar(ep, player, tmr_pasillo_inicio, tmr_pasillo_hibrido)) { ep = Keys::L; return; }*/
			if (portal_pasillo_inicio_a_mundo_humano->Teletransportar(ep, player, tmr_pasillo_inicio, tmr_mundo_humano)) { ep = Keys::L; return; }
		}

		if (ep == Keys::E) { ep = cartel1->darmensaje(ep, player, lbl_mensajes, this); return; }


	}
		   // Mundo humano
private: System::Void tmr_mundo_humano_Tick(System::Object^ sender, System::EventArgs^ e) {
	// fondo
	buffer->Graphics->DrawImage(bmp_mundo_humano, 0, 0, this->ClientRectangle.Width, this->ClientSize.Height);

	// mostrar
	portal_mundo_humano_a_pasillo_inicio->mostrar(buffer->Graphics, bmp_portal);
	portal_mundo_humano_a_pasillo_humano->mostrar(buffer->Graphics, bmp_portal);
	cartel2->mostrar(buffer->Graphics, bmp_cartel);
	cartel3->mostrar(buffer->Graphics, bmp_cartel);
	cartel4->mostrar(buffer->Graphics, bmp_cartel);
	roca1->mostrar(buffer->Graphics, bmp_roca);
	arbolmanzana1->mostrar(buffer->Graphics, bmp_arbol_manzana);
	player->mostrar(buffer->Graphics, bmp_protagonista_normal, bmp_protagonista_hacha, bmp_protagonista_objeto_ganador);

	cocinero1->mostrar(buffer->Graphics, bmp_cocinero);
	if (ep == Keys::E) { ep = cocinero1->darmensaje(ep, player, lbl_mensajes, this); }
	presidentehumano1->mostrar(buffer->Graphics, bmp_presidentehumano);
	if (ep == Keys::E) { ep = cocinero1->darmensaje(ep, player, lbl_mensajes, this); }

	if (sans3->getSansVisible()) {
		sans3->mostrar(buffer->Graphics, bmp_sans);
		sans3->colision(player, this);
		ep = sans3->darmensaje(ep, player, lbl_mensajes, this);
	}
	if (hacha->getObjetoVisible()) {
		hacha->mostrar(buffer->Graphics, bmp_hacha);
		ep = hacha->evaluarobtencionhacha(ep, player);
	}
	// mover
	portal_mundo_humano_a_pasillo_inicio->mover();
	portal_mundo_humano_a_pasillo_humano->mover();
	
	arbolmanzana1->curar(player);


	// render
	buffer->Render();

	// tp portal
	if (ep == Keys::E) {
		if (portal_mundo_humano_a_pasillo_inicio->Teletransportar(ep, player, tmr_mundo_humano, tmr_pasillo_inicio)) { ep = Keys::L; return; }
		if (portal_mundo_humano_a_pasillo_humano->Teletransportar(ep, player, tmr_mundo_humano, tmr_pasillo_humano)) { ep = Keys::L; return; }
	}
	if (ep == Keys::E) { ep = cartel2->darmensaje(ep, player, lbl_mensajes, this); }
	if (ep == Keys::E) { ep = cartel3->darmensaje(ep, player, lbl_mensajes, this); }
	if (ep == Keys::E) { ep = cartel4->darmensaje(ep, player, lbl_mensajes, this); }
	if (ep == Keys::E) { ep = roca1->darmensaje(ep, player, lbl_mensajes, this); }

}

	   // Pasillo humano
private: System::Void tmr_pasillo_humano_Tick(System::Object^ sender, System::EventArgs^ e) {
	//fondo
	buffer->Graphics->DrawImage(bmp_pasillo_humano, 0, 0, this->ClientRectangle.Width, this->ClientRectangle.Height);

	//mostrar
	portal_pasillo_humano_a_mundo_humano->mostrar(buffer->Graphics, bmp_portal);
	portal_pasillo_humano_a_mundo_ia->mostrar(buffer->Graphics, bmp_portal);
	arbolmanzana2->mostrar(buffer->Graphics, bmp_arbol_manzana);
	player->mostrar(buffer->Graphics, bmp_protagonista_normal, bmp_protagonista_hacha, bmp_protagonista_objeto_ganador);
	

	arbolmanzana3->mostrar(buffer->Graphics, bmp_arbol_manzana);

	if (sans2->getSansVisible()) {
		sans2->mostrar(buffer->Graphics, bmp_sans);
		sans2->colision(player, this);
		ep = sans2->darencuesta(ep, player, lbl_mensajes, this, Keys::A);
	}

	


	//mover
	portal_pasillo_humano_a_mundo_humano->mover();
	portal_pasillo_humano_a_mundo_ia->mover();

	arbolmanzana2->curar(player);
	arbolmanzana3->curar(player);

	//render
	buffer->Render();

	//tp portal
	if (ep == Keys::E) {
		if (portal_pasillo_humano_a_mundo_humano->Teletransportar(ep, player, tmr_pasillo_humano, tmr_mundo_humano)) { ep = Keys::L; return; }
		if (portal_pasillo_humano_a_mundo_ia->Teletransportar(ep, player, tmr_pasillo_humano, tmr_mundo_ia)) { ep = Keys::L; return; }
	}

}

	   // Mundo IA
private: System::Void tmr_mundo_ia_Tick(System::Object^ sender, System::EventArgs^ e) {
	buffer->Graphics->DrawImage(bmp_mundo_ia, 0, 0, this->ClientRectangle.Width, this->ClientSize.Height);

	portal_mundo_ia_a_pasillo_humano->mostrar(buffer->Graphics, bmp_portal);
	portal_mundo_ia_a_pasillo_ia->mostrar(buffer->Graphics, bmp_portal);
	cartel5->mostrar(buffer->Graphics, bmp_cartel);
	cartel6->mostrar(buffer->Graphics, bmp_cartel);
	cartel7->mostrar(buffer->Graphics, bmp_cartel);
	fuenteenergia1->mostrar(buffer->Graphics, bmp_fuente_energia);
	
	player->mostrar(buffer->Graphics, bmp_protagonista_normal, bmp_protagonista_hacha, bmp_protagonista_objeto_ganador);

	fuenteenergia2->mostrar(buffer->Graphics, bmp_fuente_energia);
	fuenteenergia3->mostrar(buffer->Graphics, bmp_fuente_energia);

	cerebot1->mostrar(buffer->Graphics, bmp_cerebot);
	if (ep == Keys::E) { ep = cocinero1->darmensaje(ep, player, lbl_mensajes, this); }
	perreneitor1->mostrar(buffer->Graphics, bmp_perreneitor);
	if (ep == Keys::E) { ep = perreneitor1->darmensaje(ep, player, lbl_mensajes, this); }

	if (sans5->getSansVisible()) {
		sans5->mostrar(buffer->Graphics, bmp_sans);
		sans5->colision(player, this);
		ep = sans5->darmensaje(ep, player, lbl_mensajes, this);
	}

	arrE->verificarColision(buffer->Graphics, player);
	arrE->moverTodo(buffer->Graphics);
	arrE->dibujarTodo(buffer->Graphics, androides);

	fuenteenergia1->curar(player);
	fuenteenergia2->curar(player);
	fuenteenergia3->curar(player);

	portal_mundo_ia_a_pasillo_humano->mover();
	portal_mundo_ia_a_pasillo_ia->mover();
	if (ep == Keys::E) { ep = cartel5->darmensaje(ep, player, lbl_mensajes, this); }
	if (ep == Keys::E) { ep = cartel6->darmensaje(ep, player, lbl_mensajes, this); }
	if (ep == Keys::E) { ep = cartel7->darmensaje(ep, player, lbl_mensajes, this); }

	buffer->Render();

	if (ep == Keys::E) {
		if (portal_mundo_ia_a_pasillo_humano->Teletransportar(ep, player, tmr_mundo_ia, tmr_pasillo_humano)) { ep = Keys::L; return; }
		if (portal_mundo_ia_a_pasillo_ia->Teletransportar(ep, player, tmr_mundo_ia, tmr_pasillo_ia)) { ep = Keys::L; return; }
	}

}

	   // Pasillo IA
private: System::Void tmr_pasillo_ia_Tick(System::Object^ sender, System::EventArgs^ e) {
	buffer->Graphics->DrawImage(bmp_pasillo_ia, 0, 0, this->ClientRectangle.Width, this->ClientRectangle.Height);

	portal_pasillo_ia_a_mundo_ia->mostrar(buffer->Graphics, bmp_portal);
	portal_pasillo_ia_a_mundo_hibrido->mostrar(buffer->Graphics, bmp_portal);
	player->mostrar(buffer->Graphics, bmp_protagonista_normal, bmp_protagonista_hacha, bmp_protagonista_objeto_ganador);

	if (sans4->getSansVisible()) {
		sans4->mostrar(buffer->Graphics, bmp_sans);
		sans4->colision(player, this);
		ep = sans4->darencuesta(ep, player, lbl_mensajes, this, Keys::B);
	}

	portal_pasillo_ia_a_mundo_ia->mover();
	portal_pasillo_ia_a_mundo_hibrido->mover();

	buffer->Render();

	if (ep == Keys::E) {
		if (portal_pasillo_ia_a_mundo_ia->Teletransportar(ep, player, tmr_pasillo_ia, tmr_mundo_ia)) { ep = Keys::L; return; }
		if (portal_pasillo_ia_a_mundo_hibrido->Teletransportar(ep, player, tmr_pasillo_ia, tmr_mundo_hibrido)) { ep = Keys::L; return; }
	}

}

	   // Mundo híbrido
private: System::Void tmr_mundo_hibrido_Tick(System::Object^ sender, System::EventArgs^ e) {
	buffer->Graphics->DrawImage(bmp_mundo_hibrido, 0, 0, this->ClientRectangle.Width, this->ClientSize.Height);

	portal_mundo_hibrido_a_pasillo_ia->mostrar(buffer->Graphics, bmp_portal);
	portal_mundo_hibrido_a_pasillo_hibrido->mostrar(buffer->Graphics, bmp_portal);
	cartel8->mostrar(buffer->Graphics, bmp_cartel);
	cartel9->mostrar(buffer->Graphics, bmp_cartel);
	cartel10->mostrar(buffer->Graphics, bmp_cartel);
	rocahibrida1->mostrar(buffer->Graphics, bmp_roca_hibrida);
	arbolmanzana4->mostrar(buffer->Graphics, bmp_arbol_manzana);

	player->mostrar(buffer->Graphics, bmp_protagonista_normal, bmp_protagonista_hacha, bmp_protagonista_objeto_ganador);

	metalpou1->mostrar(buffer->Graphics, bmp_metalpou);
	if (ep == Keys::E) { ep = metalpou1->darmensaje(ep, player, lbl_mensajes, this); }
	presidentehibrido1->mostrar(buffer->Graphics, bmp_presidentehibrido);
	if (ep == Keys::E) { ep = presidentehibrido1->darmensaje(ep, player, lbl_mensajes, this); }

	if (sans7->getSansVisible()) {
		sans7->mostrar(buffer->Graphics, bmp_sans);
		sans7->colision(player, this);
		ep = sans7->darmensaje(ep, player, lbl_mensajes, this);
	}
	if (objetoganador->getObjetoVisible()) {
		objetoganador->mostrar(buffer->Graphics, bmp_objetoganador);
		ep = objetoganador->evaluarobtencionganador(ep, player);
	}

	portal_mundo_hibrido_a_pasillo_ia->mover();
	portal_mundo_hibrido_a_pasillo_hibrido->mover();
	arbolmanzana4->curar(player);

	buffer->Render();

	if (ep == Keys::E) {
		if (portal_mundo_hibrido_a_pasillo_ia->Teletransportar(ep, player, tmr_mundo_hibrido, tmr_pasillo_ia)) { ep = Keys::L; return; }
		if (portal_mundo_hibrido_a_pasillo_hibrido->Teletransportar(ep, player, tmr_mundo_hibrido, tmr_pasillo_hibrido)) { ep = Keys::L; return; }
	}
	if (ep == Keys::E) { ep = cartel8->darmensaje(ep, player, lbl_mensajes, this); }
	if (ep == Keys::E) { ep = cartel9->darmensaje(ep, player, lbl_mensajes, this); }
	if (ep == Keys::E) { ep = cartel10->darmensaje(ep, player, lbl_mensajes, this); }
	if (ep == Keys::E) { ep = rocahibrida1->darmensaje(ep, player, lbl_mensajes, this); }
}

	   // Pasillo híbrido
private: System::Void tmr_pasillo_hibrido_Tick(System::Object^ sender, System::EventArgs^ e) {
	buffer->Graphics->DrawImage(bmp_pasillo_hibrido, 0, 0, this->ClientRectangle.Width, this->ClientRectangle.Height);
	
	portal_pasillo_hibrido_a_mundo_hibrido->mostrar(buffer->Graphics, bmp_portal);
	portal_pasillo_hibrido_a_pasillo_inicio->mostrar(buffer->Graphics, bmp_portal);
	player->mostrar(buffer->Graphics, bmp_protagonista_normal, bmp_protagonista_hacha, bmp_protagonista_objeto_ganador);

	if (sans6->getSansVisible()) {
		sans6->mostrar(buffer->Graphics, bmp_sans);
		sans6->colision(player, this);
		ep = sans6->darencuesta(ep, player, lbl_mensajes, this, Keys::C);
	}

	portal_pasillo_hibrido_a_mundo_hibrido->mover();
	portal_pasillo_hibrido_a_pasillo_inicio->mover();

	buffer->Render();

	if (ep == Keys::E) {
		if (portal_pasillo_hibrido_a_mundo_hibrido->Teletransportar(ep, player, tmr_pasillo_hibrido, tmr_mundo_hibrido)) {
			ep = Keys::L;
			return;
		}
		if (portal_pasillo_hibrido_a_pasillo_inicio->Teletransportar(ep, player, tmr_pasillo_hibrido, tmr_pasillo_inicio)) {
			ep = Keys::L;
			return;
		}
	}

}
private: System::Void tmr_vida_Tick(System::Object^ sender, System::EventArgs^ e) {
	progressBarVida->Value = player->getVida();
	
	if(player->getVida() <= 0 && !gameOverMostrado) {
		gameOverMostrado = true; // marcar que ya se mostró

		System::Windows::Forms::MessageBox::Show("Perdiste :c", "Game Over",
			System::Windows::Forms::MessageBoxButtons::OK,
			System::Windows::Forms::MessageBoxIcon::Exclamation);

		tmr_vida->Enabled = false; // detener el timer
		this->Close();             // cerrar el juego
	}
	if (player->getObtObjetoGanadorEuipada() && !gameOverMostrado && ep == Keys::D3) {
		gameOverMostrado = true; // marcar que ya se mostró

		System::Windows::Forms::MessageBox::Show("Ganste :)", "You Win",
			System::Windows::Forms::MessageBoxButtons::OK,
			System::Windows::Forms::MessageBoxIcon::Exclamation);

		tmr_vida->Enabled = false; // detener el timer
		this->Close();             // cerrar el juego
	}
}
private: System::Void PantallaDeJuegoEquilibrio_MouseClick(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
	std::cout << "X:" << e->X <<endl;
	std::cout << "Y:" << e->Y << endl;



}
};
}
