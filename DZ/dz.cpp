#include <iostream>
#include <fstream>
#include <cctype>

using namespace std;

const int MAX_KEYS = 20;
const int ASCII_SIZE = 128;

// 0. Автоматическое создание key.txt и source.txt, если их нет рядом с программой
void initDefaultFiles(const char* keyFilename, const char* srcFilename) {
    ifstream checkKey(keyFilename);
    if (!checkKey) {
        ofstream outKey(keyFilename);
        outKey << "apple banana cherry delta eagle forest grape house island jungle "
               << "lemon mango night ocean paper queen river stone tiger zebra";
        outKey.close();
        cout << "Создан файл кодового блокнота: " << keyFilename << "\n";
    } else {
        checkKey.close();
    }

    ifstream checkSrc(srcFilename);
    if (!checkSrc) {
        ofstream outSrc(srcFilename);
        outSrc << "abracadabra banana programming language algorithm data structure "
               << "caesar cipher ascii table test message";
        outSrc.close();
        cout << "Создан файл исходного текста: " << srcFilename << "\n";
    } else {
        checkSrc.close();
    }
}

// 1. Функция формирования массива ключей из кодового блокнота (без string)
int buildKeys(const char* keyFilename, int keys[], int maxKeys) {
    ifstream in(keyFilename);
    if (!in) {
        cout << "Ошибка: не удалось открыть файл " << keyFilename << "\n";
        return 0;
    }

    int count = 0;
    int sum = 0;
    bool inWord = false;
    char ch;

    while (count < maxKeys && in.get(ch)) {
        unsigned char uch = static_cast<unsigned char>(ch);
        if (isspace(uch)) {
            if (inWord) {
                keys[count] = sum % ASCII_SIZE;
                count++;
                sum = 0;
                inWord = false;
            }
        } else {
            sum += uch;
            inWord = true;
        }
    }

    if (inWord && count < maxKeys) {
        keys[count] = sum % ASCII_SIZE;
        count++;
    }

    in.close();
    return count;
}

// 2. Функция кодирования исходного файла и сбора статистики
int encodeFile(const char* srcFilename, const char* encFilename,
               const int keys[], int keyCount, int stat[ASCII_SIZE][ASCII_SIZE]) {
    ifstream in(srcFilename, ios::binary);
    ofstream out(encFilename, ios::binary);
    if (!in || !out) {
        cout << "Ошибка открытия файлов при кодировании!\n";
        return 0;
    }

    for (int i = 0; i < ASCII_SIZE; ++i) {
        for (int j = 0; j < ASCII_SIZE; ++j) {
            stat[i][j] = 0;
        }
    }

    char ch;
    int pos = 0;
    while (in.get(ch)) {
        unsigned char orig = static_cast<unsigned char>(ch) % ASCII_SIZE;
        int shift = keys[pos % keyCount];
        unsigned char encoded = (orig + shift) % ASCII_SIZE;

        out.put(static_cast<char>(encoded));
        stat[orig][encoded]++;
        pos++;
    }

    in.close();
    out.close();
    return pos;
}

// 3. Функция декодирования файла
void decodeFile(const char* encFilename, const char* decFilename,
                const int keys[], int keyCount) {
    ifstream in(encFilename, ios::binary);
    ofstream out(decFilename, ios::binary);
    if (!in || !out) {
        cout << "Ошибка открытия файлов при декодировании!\n";
        return;
    }

    char ch;
    int pos = 0;
    while (in.get(ch)) {
        unsigned char encoded = static_cast<unsigned char>(ch) % ASCII_SIZE;
        int shift = keys[pos % keyCount];
        unsigned char decoded = (encoded - shift + ASCII_SIZE) % ASCII_SIZE;

        out.put(static_cast<char>(decoded));
        pos++;
    }

    in.close();
    out.close();
}

// 4. Простой вывод статистики для выбранного символа без псевдографики
void printCharStats(char target, const int stat[ASCII_SIZE][ASCII_SIZE],
                    int keyCount, int sourceLen) {
    unsigned char code = static_cast<unsigned char>(target) % ASCII_SIZE;
    int totalInSource = 0;
    int variantsCount = 0;

    for (int j = 0; j < ASCII_SIZE; ++j) {
        if (stat[code][j] > 0) {
            totalInSource += stat[code][j];
            variantsCount++;
        }
    }

    cout << "\nСимвол\tКол-во в исх.\tКол-во вар-ов\tРазмер блокнота\tДлина исх-ый\n";
    cout << target << "\t"
         << totalInSource << "\t\t"
         << variantsCount << "\t\t"
         << keyCount << "\t\t"
         << sourceLen << "\n";
}

int main() {
    initDefaultFiles("key.txt", "source.txt");

    int keys[MAX_KEYS];
    int stat[ASCII_SIZE][ASCII_SIZE];

    int keyCount = buildKeys("key.txt", keys, MAX_KEYS);
    if (keyCount == 0) {
        return 1;
    }

    cout << "Сформированный массив ключей (" << keyCount << " шт.): ";
    for (int i = 0; i < keyCount; ++i) {
        cout << keys[i] << " ";
    }
    cout << "\n";

    int sourceLen = encodeFile("source.txt", "encoded.txt", keys, keyCount, stat);
    decodeFile("encoded.txt", "decoded.txt", keys, keyCount);

    cout << "Кодирование (encoded.txt) и декодирование (decoded.txt) завершены.\n";

    char choice;
    do {
        char ch;
        cout << "\nВведите символ из исходного текста для просмотра статистики: ";
        cin >> ch;

        printCharStats(ch, stat, keyCount, sourceLen);

        cout << "Проверить другой символ? (y/n): ";
        cin >> choice;
    } while (choice == 'y' || choice == 'Y');

    return 0;
}
