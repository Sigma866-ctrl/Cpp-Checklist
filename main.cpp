#include <cstring>
#include <functional>
#include <iostream>
#include <set>
#include <vector>
#include <algorithm>

class task {
private :
    static int nextId;
    std::string description;

public:
    int id;
    bool done = false;
    explicit task(const std::string& desc) : description(desc) {
        id = nextId++;
    }
    void display() const{
        if (done == 1) {
            std::cout << id << ") " << description << " (Done)" << std::endl;
        }
        else {
            std::cout << id << ") " << description << " (X)" << std::endl;
        }
    }
};

std::vector<task> add_tasks() {
    std::vector<task> TodoList = {};
    std::string desc;
     do {
        std::cout << "Si vous voulez ajouter une tache, ecrivez son titre. 'Enter' pour Stopper " <<std::endl;
        std::getline(std::cin, desc);
        if (desc == "") break;
        TodoList.emplace_back(desc);
    }
    while (true);
    return TodoList;
}

void display_tasks(const std::vector<task> &liste) {
    if (liste.empty()) {
        std::cout << "Liste vide" << std::endl;
        return;
    }
    for (const auto& task : liste) {
        task.display();
    }
}

void delete_tasks(std::vector<task> &taches) {
    int choix;
    std::set<int> taches_existantes = {};
    for (auto& t:taches) {
        taches_existantes.emplace(t.id);
        //std::cout << t.id << std::endl;
    }
    if (taches.empty()) {
        std::cout << "Liste vide" << std::endl;
        return;
    }

    display_tasks(taches);
    std::cout << "Quel est l'identiafiant de la tache a supprimer " << std::endl;
    std::cin >> choix;
    while (taches_existantes.find(choix) == taches_existantes.end()) {
        std::cout << "Mauvaise valeur" << std::endl;
        std::cin >> choix;
    }
    auto it = std::find_if(taches.begin(), taches.end(),
        [choix](const task &t) { return t.id == choix; });

    if (it != taches.end()) {
        taches.erase(it);
        std::cout << "Tache supprimee.\n";
    } else {
        std::cout << "ID introuvable.\n";
    }
}



void complete_tasks(std::vector<task> &taches) {
    int choix_tache = 0;
    std::set<int> taches_existantes = {};
    for (auto& t:taches) {
        taches_existantes.emplace(t.id);
        //std::cout << t.id << std::endl;
    }
    if (taches.empty()) {
        std::cout << "Liste vide" << std::endl;
        return;
    }
    display_tasks(taches);
    std::cout << "ID de la tache a completer"<< std::endl;
    std::cin >> choix_tache;
    while (taches_existantes.find(choix_tache) == taches_existantes.end()) {
        std::cout << "identifiant invalide" << std::endl;
        std::cout << "ID de la tache a completer"<< std::endl;
        std::cin >> choix_tache;
    }
    auto it = std::find_if(taches.begin(), taches.end(),
        [choix_tache](const task &t) { return t.id == choix_tache; });

    if (it != taches.end()) {
        it -> done = true;
        std::cout << "Tache completee.\n";
    } else {
        std::cout << "ID introuvable.\n";
    }
}
int task::nextId = 1;

int main() {
    std::cout << "Bienvenue sur la ToDoList du GOAT " << std::endl;
    std::vector<task> taches = add_tasks();
    std::vector<task> buffer_taches;
    int choix;

    do {
        std::cout << "1) Ajouter une tache" << std::endl;
        std::cout << "2) Supprimer une tache" << std::endl;
        std::cout << "3) Afficher le menu"<<std::endl;
        std::cout << "4) Cocher des taches"<<std::endl;

        std::cout << "9) Quitter" << std::endl;

        std::cin >> choix;
        switch (choix) {
            case 1: {
                while (getchar() != '\n');
                buffer_taches = add_tasks();
                taches.insert( taches.end(), buffer_taches.begin(), buffer_taches.end());
                system("pause");
                system("cls");
                continue;
            }   //j'ai du vider le buffer pour que add_tasks
                //ne manipule pas un buffer avec '\n' du menu
            case 2:
                delete_tasks(taches);
                system("pause");
                system("cls");
                continue;
            case 3: {
                display_tasks(taches);
                system("pause");
                system("cls");
                continue;
            }
            case 4: {
                complete_tasks(taches);
                system("pause");
                system("cls");
                continue;
            }
            case 9: return 0;
            default: std::cout << "Valeur inconnue -_-" << std::endl;
        }
        while (getchar() != '\n'); // vider le Buffer
    }while (true) ;
}