
#ifndef MAINWINDOW_HPP
#define MAINWINDOW_HPP
#pragma once

#include <wx/wx.h>
#include "../Panels.hpp"


class MainWindow : public wxFrame {
public:
    MainWindow(const wxString& title, const wxPoint& pos, const wxSize& size)
        : wxFrame(NULL, wxID_ANY, title, pos, size) {

        currentPanel = new wxPanel(this, wxID_ANY);
        new wxStaticText(currentPanel, wxID_ANY, "Главный экран. Клик ПКМ для меню.", wxPoint(20, 20));

        currentPanel->Bind(wxEVT_CONTEXT_MENU, &MainWindow::OnContextMenu, this);

        Bind(wxEVT_MENU, &MainWindow::OnSwitchToPanel, this, ID_DISHES_SHOW);
        Bind(wxEVT_MENU, &MainWindow::OnSwitchToPanel, this, ID_DISHES_ADD);
        Bind(wxEVT_MENU, &MainWindow::OnSwitchToPanel, this, ID_DISHES_DELETE);
        Bind(wxEVT_MENU, &MainWindow::OnSwitchToPanel, this, ID_DISHES_FIND);
        Bind(wxEVT_MENU, &MainWindow::OnSwitchToPanel, this, ID_DISHES_LOAD_SAVE);

        Bind(wxEVT_MENU, &MainWindow::OnSwitchToPanel, this, ID_ORDERS_SHOW);
        Bind(wxEVT_MENU, &MainWindow::OnSwitchToPanel, this, ID_ORDERS_ADD);
        Bind(wxEVT_MENU, &MainWindow::OnSwitchToPanel, this, ID_ORDERS_DELETE);
        Bind(wxEVT_MENU, &MainWindow::OnSwitchToPanel, this, ID_ORDERS_FIND);
        Bind(wxEVT_MENU, &MainWindow::OnSwitchToPanel, this, ID_ORDERS_LOAD_SAVE);

        Bind(wxEVT_MENU, &MainWindow::OnSwitchToPanel, this, ID_DEBUG);
        Bind(wxEVT_MENU, &MainWindow::OnSwitchToPanel, this, ID_MAIN);
        
    }

private:
    wxPanel* currentPanel;

    void OnContextMenu(wxContextMenuEvent& event) {
        wxMenu mainMenu;

        //Создаем подменю Справочника Блюда
        wxMenu* DishMenu = new wxMenu;
        DishMenu->Append(ID_DISHES_SHOW, "Отображение");
        DishMenu->Append(ID_DISHES_ADD, "Добавление");
        DishMenu->Append(ID_DISHES_DELETE, "Удаление");
        DishMenu->Append(ID_DISHES_FIND, "Поиск");
        DishMenu->Append(ID_DISHES_LOAD_SAVE, "Загрузка из файла");

        //Создаем подменю Справочника Заказы
        wxMenu* OrderMenu = new wxMenu;
        OrderMenu->Append(ID_ORDERS_SHOW, "Отображение");
        OrderMenu->Append(ID_ORDERS_ADD, "Добавление");
        OrderMenu->Append(ID_ORDERS_DELETE, "Удаление");
        OrderMenu->Append(ID_ORDERS_FIND, "Поиск");
        OrderMenu->Append(ID_ORDERS_LOAD_SAVE, "Загрузка из файла");

        mainMenu.Append(ID_MAIN, "Главное окно");
        mainMenu.AppendSubMenu(DishMenu, "Блюда");
        mainMenu.AppendSubMenu(OrderMenu, "Заказы");
        mainMenu.Append(ID_REPORT, "Отчёт");
        mainMenu.Append(ID_DEBUG, "Отладка");


        // Получаем текущую позицию мыши в экранных координатах
        wxPoint screenPos = wxGetMousePosition();

        // Переводим экранные координаты в клиентские для этого окна
        wxPoint clientPos = ScreenToClient(screenPos);

        PopupMenu(&mainMenu, clientPos);
    }
    

    void OnSwitchToPanel(wxCommandEvent& event) {

        wxPanel* newPanel = nullptr;

        switch (event.GetId()) {
        case ID_DISHES_SHOW:
            newPanel = new Panel_Dishes_SHOW(this);
            break;
        case ID_DISHES_ADD:
            newPanel = new Panel_Dishes_ADD(this);
            break;
        case ID_DISHES_DELETE:
            newPanel = new Panel_Dishes_DELETE(this);
            break;
        case ID_DISHES_FIND:
            newPanel = new Panel_Dishes_FIND(this);
            break;
        case ID_DISHES_LOAD_SAVE:
            newPanel = new Panel_Dishes_LOAD_SAVE(this);
            break;


        case ID_ORDERS_SHOW:
            newPanel = new Panel_Orders_SHOW(this);
            break;
        case ID_ORDERS_ADD:
            newPanel = new Panel_Orders_ADD(this);
            break;
        case ID_ORDERS_DELETE:
            newPanel = new Panel_Orders_DELETE(this);
            break;
        case ID_ORDERS_FIND:
            newPanel = new Panel_Orders_FIND(this);
            break;
        case ID_ORDERS_LOAD_SAVE:
            newPanel = new Panel_Orders_LOAD_SAVE(this);
            break;


        case ID_DEBUG:
            newPanel = new Panel_DEBUG(this);
            break;
        case ID_MAIN:
            newPanel = new Panel_MAIN(this);
            break;
        default:
            break;
        }

        ReplacePanel(newPanel);

    }
    

    void ReplacePanel(wxPanel* newPanel) {
        if (currentPanel)
            currentPanel->Destroy();

        currentPanel = newPanel;
        currentPanel->Bind(wxEVT_CONTEXT_MENU, &MainWindow::OnContextMenu, this);
        Layout();
    }
};


// Класс приложения
class MyApp : public wxApp {
public:
    virtual bool OnInit() {
        // Создаем и показываем главное окно
        MainWindow* frame = new MainWindow("KProject", wxPoint(100, 100), wxSize(800, 400));
        frame->Show(true);
        return true;
    }
};


#endif // MAINWINDOW_HPP