#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

const int MAX_SIZE = 20;

struct Recipe {
    char name[25];
    char category[15];
    int time;
    int calories;
};

// 1. Вывод массива на экран
void printArray(const Recipe arr[], int count) {
    if (count == 0) {
        cout << "Massiv pust.\n";
        return;
    }
    for (int i = 0; i < count; ++i) {
        cout << i + 1 << ". " << arr[i].name
             << " | " << arr[i].category
             << " | Time: " << arr[i].time << " min"
             << " | Cal: " << arr[i].calories << "\n";
    }
}

// 2. Добавление элемента в конец массива
void addElement(Recipe arr[], int& count) {
    if (count >= MAX_SIZE) {
        cout << "Oshibka: dostignut maksimum (20 elementov)!\n";
        return;
    }
    cout << "Nazvanie (latinitsey, bez probelov): ";
    cin >> arr[count].name;
    cout << "Kategoriya (latinitsey, bez probelov): ";
    cin >> arr[count].category;
    cout << "Vremya prigotovleniya (int): ";
    cin >> arr[count].time;
    cout << "Kalorii (int): ";
    cin >> arr[count].calories;

    count++;
    cout << "Zapis dobavlena.\n";
}

// 3. Удаление элемента по номеру записи (от 1 до count)
void deleteElement(Recipe arr[], int& count) {
    if (count == 0) {
        cout << "Massiv pust, udalyat nechego.\n";
        return;
    }
    int num;
    cout << "Vvedite nomer zapisi dlya udaleniya (1-" << count << "): ";
    cin >> num;

    if (num < 1 || num > count) {
        cout << "Oshibka: neverny nomer zapisi!\n";
        return;
    }
    for (int i = num - 1; i < count - 1; ++i) {
        arr[i] = arr[i + 1];
    }
    count--;
    cout << "Zapis udalena.\n";
}

// 4. Запись массива в бинарный файл
void saveToFile(const Recipe arr[], int count, const char* filename) {
    ofstream out(filename, ios::binary);
    if (!out) {
        cout << "Oshibka otkrytiya fayla dlya zapisi!\n";
        return;
    }
    out.write((char*)&count, sizeof(count));
    out.write((char*)arr, count * sizeof(Recipe));
    out.close();
    cout << "Sohraneno v " << filename << "\n";
}

// 5. Чтение массива из бинарного файла и вывод на экран
void loadFromFile(Recipe arr[], int& count, const char* filename) {
    ifstream in(filename, ios::binary);
    if (!in) {
        cout << "Oshibka: fayl ne nayden!\n";
        return;
    }
    in.read((char*)&count, sizeof(count));
    in.read((char*)arr, count * sizeof(Recipe));
    in.close();
    cout << "Zagruzheno iz " << filename << ":\n";
    printArray(arr, count);
}

int main() {
    Recipe recipes[MAX_SIZE] = {
        {"Borscht", "Soup", 60, 350},
        {"Caesar", "Salad", 15, 280},
        {"Pancakes", "Dessert", 25, 420}
    };
    int count = 3;
    const char* filename = "recipes.bin";
    int choice;

    do {
        cout << "\n--- MENU ---\n"
             << "1. Vyvod massiva na ekran\n"
             << "2. Dobavlenie elementa\n"
             << "3. Udalenie elementa\n"
             << "4. Zapis massiva v fayl\n"
             << "5. Chtenie massiva iz fayla s vyvodom na ekran\n"
             << "6. Vyhod\n"
             << "Vybor: ";
        cin >> choice;

        switch (choice) {
            case 1: printArray(recipes, count); break;
            case 2: addElement(recipes, count); break;
            case 3: deleteElement(recipes, count); break;
            case 4: saveToFile(recipes, count, filename); break;
            case 5: loadFromFile(recipes, count, filename); break;
            case 6: cout << "Vyhod.\n"; break;
            default: cout << "Neverny punkt menu!\n";
        }
    } while (choice != 6);

    return 0;
}
