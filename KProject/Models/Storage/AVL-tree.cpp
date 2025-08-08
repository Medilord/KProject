

#ifndef AVLTREE_CPP
#define AVLTREE_CPP

//#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
//#include <regex>
#include <cstring>
#include "IStorage.cpp"

/*
bool is_valid_key(std::string line) {
     Данная функция использует регулярные выражения для проверки ввода.
    Фамилия;Имя;Отчество;День;Месяц;Год;
    
    static const std::regex LineRegExp("(([A-Z][a-z]+;)([A-Z][a-z]+;)([A-Z][a-z]+;)(0[1-9]|[12][0-9]|3[01]);(0[1-9]|1[012]);(19[0-9]{2}|20[01][0-9]|202[0-4]);)");

    return std::regex_match(line, LineRegExp);
}*/


template<typename Key, typename ListType>
class avl_tree : StorageIntarface<Key> {
private:

    using indexType = uint32_t;

    const std::string Up_corner = "/-";
    const std::string L_corner = "\\-";
    const std::string Vertical_line = "| ";

	struct node {	
        Key key;

		short balance_f = 0;
		node* left = nullptr;
		node* right = nullptr;
        ListType* value = nullptr;

        node(const Key& key, const indexType& index) : key(key) {
            value = new ListType;
            value->push_front(index);
        }
	};


    node* balanceL(node* root, bool& change_bf) {
        node* son, *grandson;

        if (root->balance_f == -1) {
            root->balance_f = 0;
            if (root->left != nullptr) {
                change_bf = false;
            }
            return root;
        }
        
        if (root->balance_f == 0) {
            root->balance_f = 1;
            return root;
        }

        if (root->balance_f == 1){
            //root->balance_f = 2;
            son = root->right;
            if (son->balance_f >= 0) {
                root->right = son->left;
                son->left = root;

                if (son->balance_f == 0) {
                    root->balance_f = 1;
                    son->balance_f = -1;
                    change_bf = false;
                }
                else {
                    root->balance_f = 0;
                    son->balance_f = 0;
                }
                root = son;
            }
            else {
                grandson = son->left;
                son->left = grandson->right;
                grandson->right = son;
                root->right = grandson->left;
                grandson->left = root;

                if (grandson->balance_f == 1) { root->balance_f = -1; }
                else { root->balance_f = 0; }
                if (grandson->balance_f == -1) { son->balance_f = 1; }
                else { son->balance_f = 0; }

                grandson->balance_f = 0;
                root = grandson;
            }
        }
        return root;
    }

    node* balanceR(node* root, bool& change_bf) {
        node* son, * grandson;

        if (root->balance_f == 1) {
            root->balance_f = 0;
            if (root->right != nullptr) {
                change_bf = false;
            }
            return root;
        }

        if (root->balance_f == 0) {
            root->balance_f = -1;
            return root;
        }

        if (root->balance_f == -1) {
            //root->balance_f = -2;
            son = root->left;
            if (son->balance_f <= 0) {
                root->left = son->right;
                son->right = root;

                if (son->balance_f == 0) {
                    root->balance_f = -1;
                    son->balance_f = 1;
                    change_bf = false;
                }
                else {
                    root->balance_f = 0;
                    son->balance_f = 0;

                }

                root = son;
            }
            else {
                grandson = son->right;
                son->right = grandson->left;
                grandson->left = son;
                root->left = grandson->right;
                grandson->right = root;

                if (grandson->balance_f == -1) { root->balance_f = 1; }
                else { root->balance_f = 0; }
                if (grandson->balance_f == 1) { son->balance_f = -1; }
                else { son->balance_f = 0; }

                grandson->balance_f = 0;
                root = grandson;
            }
        }
        return root;
    }
   
    node* find_min(node*& right, bool& change_bf) {
        node* min;
        if (right->left != nullptr) {
            min = find_min(right->left, change_bf);
            if (change_bf == true) {
                if (right->balance_f == 0) {
                    change_bf = false;
                }

                right = balanceL(right, change_bf); }
        }
        else {
            min = right;
            right = right->right;
            change_bf = true;
        }
        return min;
    }


    node* insert(node* root, const Key& key, const indexType& index, bool& change_bf, bool& isInserted) {
        node *son, *grandson;

        if (root == nullptr) {
            change_bf = true;
            return new node(key, index);
        }
        if (key < root->key) {
            root->left = insert(root->left, key, index, change_bf, isInserted);
            if (change_bf == true) {
                if ((root->balance_f == -1) and (root->left->balance_f != 0)) { 
                    change_bf = false; }
                return balanceR(root, change_bf);
            }
        }
        else if (key > root->key) {
            root->right = insert(root->right, key, index, change_bf, isInserted);
            if (change_bf == true) {
                if ((root->balance_f == 1) and (root->right->balance_f != 0)) {
                    change_bf = false;
                }
                return balanceL(root, change_bf);
            }
        }
        else {
            root->value->push_front(index);
            change_bf = false;
            return root;
        }
        return root;
    }

    node* remove(node* root, const Key& key, bool& change_bf, 
    const std::function<bool(int)>& deleteMatch, bool& isDeleted) {

        if (root == nullptr) {
            change_bf = false;
            return nullptr;
        }
        if (key < root->key) {
            root->left = remove(root->left, key, change_bf, deleteMatch, isDeleted);
            if (change_bf == true) {
                if (root->balance_f == 0) {
                    change_bf = false;
                }
                root = balanceL(root, change_bf);
            }
        }
        else if (key > root->key) {
            root->right = remove(root->right, key, change_bf, deleteMatch, isDeleted);

            if (change_bf == true) {
                if (root->balance_f == 0) {
                    change_bf = false;
                }
                root = balanceR(root, change_bf);
                
            }
        }
        else { // Случай равенства ключей 
            
            for (auto iter = root->value->begin(); iter != root->value->end(); iter++) {
                indexType index = iter->getNode()->getData();
                if (deleteMatch(root->value, index)) {
                    root->value->remove(iter);
                }
            }

            if (!root->value->empty()) {
                return root;
            }

            delete root->value;
            node* left = root->left;
            node* right = root->right;
            delete root;

            
            if (left == nullptr) {
                change_bf = true;
                return right;
            }
            if (right == nullptr) {
                change_bf = true;
                return left;
            }

            node* min = find_min(right, change_bf);
            min->left = left;
            min->right = right;
            root = min;
            if (change_bf == true) {
                root = balanceR(root, change_bf);
            }
            if (root->balance_f == -1) {
                change_bf = false;
            }
        }
        return root;
    }

    bool find(const node* root, const Key& key, const std::function<bool(int)>& Match) {

        if (root == nullptr) {
            return nullptr;
        }
        if (root->key < key) {
            return find(root->right, key);
        }
        if (root->key > key) {
            return find(root->left, key);
        }
        for (auto iter = root->value->begin(); iter != root->value->end(); iter++) {
            indexType index = iter->getNode()->getData();
            if (Match(index)) {
                return true;
            }
        }
        return false; // Случай равенства ключей
    }


public:
	node* top;
	avl_tree() : top(nullptr) { } 

    bool insert(const Key& key, const indexType& index) override {
        bool change_bf = false, isInserted = false;
        top = insert(top, key, index, change_bf, isInserted);
        return isInserted;
    }

    bool remove(const Key& key, const std::function<bool(int)>& deleteMatch) override {
        bool change_bf = false, isDeleted = false;
        top = remove(top, key, change_bf, deleteMatch, isDeleted);
        return isDeleted;
    }

    bool find(const Key& key, const std::function<bool(int)>& Match) override {

        return find(top, key, Match);
    }

    /*
    void Print_tree(const node* root, std::string Rpref = "", std::string Cpref = "", std::string Lpref = "") {
        if (root == nullptr) {
            return;
        }
        if (root->right != nullptr) {
            Print_tree(root->right, Rpref + "  ", Rpref + Up_corner, Rpref + Vertical_line);
        }
        std::cout << Cpref << root->key << " ";
        root->value->print_list();
        std::cout << "\n";

        if (root->left != nullptr) {
            Print_tree(root->left, Lpref + Vertical_line, Lpref + L_corner, Lpref + "  ");
        }
    }

    void Post_Order(const node* root, std::ofstream &outputFile) {

        if (root == nullptr) {
            return;
        }
         Post_Order(root->left, outputFile);
         Post_Order(root->right, outputFile);

         outputFile << root->key << " ";
         root->value->write_in_file(outputFile);
         outputFile << "\n";
    }
    */

    void Clear(node* root) {
        if (root == nullptr) {
            return;
        }
        Clear(root->left);
        Clear(root->right);

        root->value->to_delete_list();
            delete root;
            root = nullptr;
    }

};

#endif //AVLTREE_CPP