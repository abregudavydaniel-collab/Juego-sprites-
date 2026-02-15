#pragma once
#include "Estructura.h"
#include "Protagonista.h"
#include <string>

class RocaHibrida : public Estructura {
private:
    std::string mensaje;
    bool visible; // estado del mensaje
public:
    RocaHibrida(std::string t, int x, int y, Bitmap^ bmp_rocahibrida)
        : Estructura(x, y, bmp_rocahibrida) {
        mensaje = t;
        visible = false;
    }

    ~RocaHibrida() {}

    // Mostrar u ocultar mensaje en un Label pasado como parámetro
    Keys darmensaje(Keys e, Protagonista* player, System::Windows::Forms::Label^ lbl, System::Windows::Forms::Form^ form) {
        if (e == Keys::E && player->getColision().IntersectsWith(this->getColision())) {
            if (!visible) {
                // Configurar Label
                lbl->Text = gcnew System::String(mensaje.c_str());
                lbl->Font = gcnew System::Drawing::Font("Arial", 16, System::Drawing::FontStyle::Bold);
                lbl->ForeColor = System::Drawing::Color::Black;
                lbl->BackColor = System::Drawing::Color::Peru;
                lbl->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;

                // Marquito (borde)
                lbl->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
                // También puedes usar Fixed3D para un borde más profundo:
                // lbl->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;

                // Centrar en el formulario
                lbl->AutoSize = true; // ajusta tamaño al texto
                lbl->Left = (form->ClientSize.Width - lbl->PreferredWidth) / 2;
                lbl->Top = (form->ClientSize.Height - lbl->PreferredHeight) / 2;

                lbl->Visible = true;
                visible = true;
                return Keys::L;
            }
            else {
                lbl->Visible = false;
                visible = false;
                return Keys::L; // retornar L al cerrar el mensaje
            }
        }
        return e; // si no pasa nada, retorna la tecla original
    }
};