

#ifndef PANELS_HPP
#define PANELS_HPP
#include <wx/wx.h>


class PanelInterface : public wxPanel {
public:
    
    PanelInterface(wxWindow* parent) : wxPanel(parent, wxID_ANY) {}


};


class Panel_Dishes_SHOW : public PanelInterface {
public:
    Panel_Dishes_SHOW(wxWindow* parent)
        : PanelInterface(parent) {
        new wxStaticText(this, wxID_ANY, "Блюда-справочник", wxPoint(20, 20));
    }
};
class Panel_Dishes_ADD : public PanelInterface {
public:
    Panel_Dishes_ADD(wxWindow* parent)
        : PanelInterface(parent) {
        new wxStaticText(this, wxID_ANY, "Блюда-добавление", wxPoint(20, 20));
    }
};
class Panel_Dishes_DELETE : public PanelInterface {
public:
    Panel_Dishes_DELETE(wxWindow* parent)
        : PanelInterface(parent) {
        new wxStaticText(this, wxID_ANY, "Блюда-удаление", wxPoint(20, 20));
    }
};
class Panel_Dishes_FIND : public PanelInterface {
public:
    Panel_Dishes_FIND(wxWindow* parent)
        : PanelInterface(parent) {
        new wxStaticText(this, wxID_ANY, "Блюда-поиск", wxPoint(20, 20));
    }
};
class Panel_Dishes_LOAD_SAVE : public PanelInterface {
public:
    Panel_Dishes_LOAD_SAVE(wxWindow* parent)
        : PanelInterface(parent) {
        new wxStaticText(this, wxID_ANY, "Блюда-Загрузка из файла / Сохранение в файл", wxPoint(20, 20));
    }
};





class Panel_Orders_SHOW : public PanelInterface {
public:
    Panel_Orders_SHOW(wxWindow* parent)
        : PanelInterface(parent) {
        new wxStaticText(this, wxID_ANY, "Заказы-справочник", wxPoint(20, 20));
    }
};
class Panel_Orders_ADD : public PanelInterface {
public:
    Panel_Orders_ADD(wxWindow* parent)
        : PanelInterface(parent) {
        new wxStaticText(this, wxID_ANY, "Заказы-добавление", wxPoint(20, 20));
    }
};
class Panel_Orders_DELETE : public PanelInterface {
public:
    Panel_Orders_DELETE(wxWindow* parent)
        : PanelInterface(parent) {
        new wxStaticText(this, wxID_ANY, "Заказы-удаление", wxPoint(20, 20));
    }
};
class Panel_Orders_FIND : public PanelInterface {
public:
    Panel_Orders_FIND(wxWindow* parent)
        : PanelInterface(parent) {
        new wxStaticText(this, wxID_ANY, "Заказы-поиск", wxPoint(20, 20));
    }
};
class Panel_Orders_LOAD_SAVE : public PanelInterface {
public:
    Panel_Orders_LOAD_SAVE(wxWindow* parent)
        : PanelInterface(parent) {
        new wxStaticText(this, wxID_ANY, "Заказы-Загрузка из файла / Сохранение в файл", wxPoint(20, 20));
    }
};



class Panel_DEBUG : public PanelInterface {
public:
    Panel_DEBUG(wxWindow* parent)
        : PanelInterface(parent) {
        new wxStaticText(this, wxID_ANY, "Отладчик", wxPoint(20, 20));
    }
};


class Panel_MAIN : public PanelInterface {
public:
    Panel_MAIN(wxWindow* parent)
        : PanelInterface(parent) {
        new wxStaticText(this, wxID_ANY, "Привет, мир!", wxPoint(20, 20));
    }
};





enum ID_PANELS{
    ID_DISHES_SHOW = 101,
    ID_DISHES_ADD,
    ID_DISHES_DELETE,
    ID_DISHES_FIND,
    ID_DISHES_LOAD_SAVE,
    
    ID_ORDERS_SHOW,
    ID_ORDERS_ADD,
    ID_ORDERS_DELETE,
    ID_ORDERS_FIND,
    ID_ORDERS_LOAD_SAVE,

    ID_DEBUG,
    ID_REPORT,///////////////////////////
    ID_MAIN
};

#endif // PANELS_HPP
