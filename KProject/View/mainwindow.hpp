
#ifndef MAINWINDOW_HPP
#define MAINWINDOW_HPP
#pragma once

#include <wx/wx.h>

// Класс главного окна
class MainWindow : public wxFrame {
    const int Width = 800;
    const int Height = 400;
public:

    MainWindow(const wxString& title) : wxFrame(nullptr, wxID_ANY, title, wxDefaultPosition, wxSize(Width, Height)) {

        SetClientSize(Width, Height);
        SetIcon(wxIcon(wxT("kit.ico"), wxBITMAP_TYPE_ICO));
        Centre();

        
        // Создаем панель для размещения элементов
        wxPanel* panel = new wxPanel(this, wxID_ANY);

        // Создаем кнопку
        wxButton* button = new wxButton(panel, wxID_EXIT, "Нажми меня!", wxPoint(20, 20));
        
        // Обработчик нажатия кнопки
        button->Bind(wxEVT_BUTTON, /*[](wxCommandEvent&) {
            wxMessageBox("Привет, мир!", "Сообщение");
            }*/ &MainWindow::OnQuit, this);
        /*
        */




    }


    void OnQuit(wxCommandEvent& event) {
        Close(true);
    }
};








// Класс приложения
class MyApp : public wxApp {
public:
    virtual bool OnInit() {
        // Создаем и показываем главное окно
        MainWindow* frame = new MainWindow("KProject");
        frame->Show(true);
        return true;
    }
};


#endif // MAINWINDOW_HPP