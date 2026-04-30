#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
#include <thread>
#include <chrono>

#ifdef _WIN32
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")
#endif

using namespace std;

// Настройки звукового файла (оставьте пустым для системного звука)
const string DRAW_SOUND = "get_card.wav";

// Структура для карты (значение + масть)
struct Card {
    int value;      // Значение карты (2-11)
    string suit;    // Масть (♠ ♥ ♦ ♣)
};

// Функция для настройки кодировки консоли
void setupConsole() {
#ifdef _WIN32
    // Для Windows: устанавливаем UTF-8
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

// Функция для создания колоды карт
vector<Card> createDeck() {
    vector<Card> deck;
    string suits[] = { "♠", "♥", "♦", "♣" };  // Пики, Червы, Бубны, Трефы

    // Создаем колоду: 52 карты
    for (int i = 0; i < 4; i++) {  // 4 масти
        // Карты от 2 до 10
        for (int j = 2; j <= 10; j++) {
            Card card;
            card.value = j;
            card.suit = suits[i];
            deck.push_back(card);
        }

        // Валет, Дама, Король (значение 10)
        for (int k = 0; k < 3; k++) {
            Card card;
            card.value = 10;
            card.suit = suits[i];
            deck.push_back(card);
        }

        // Туз (значение 11)
        Card ace;
        ace.value = 11;
        ace.suit = suits[i];
        deck.push_back(ace);
    }

    return deck;
}

// Функция для перемешивания колоды (можно улучшить на Fisher-Yates)
void shuffleDeck(vector<Card>& deck) {
    for (int i = 0; i < deck.size(); i++) {
        int randomIndex = rand() % deck.size();
        Card temp = deck[i];
        deck[i] = deck[randomIndex];
        deck[randomIndex] = temp;
    }
}

// Функция для взятия карты из колоды
Card drawCard(vector<Card>& deck) {
    if (deck.empty()) {
        cout << "Колода закончилась! Создаем новую..." << endl;
        deck = createDeck();
        shuffleDeck(deck);
    }

    Card card = deck.back();
    deck.pop_back(); // берем карту из колоды и удаляем 
    return card;
}

// Функция для отображения значения карты
string cardValueToString(int value) {
    if (value == 11) {
        return "A";  // Туз
    }
    else {
        return to_string(value);
    }
}

// Функция для показа всех карт в руке горизонтально
void showHandWithCards(vector<Card>& hand, string playerName, bool hideFirst = false) {
    cout << "\n" << playerName << ":" << endl;

    // Рисуем карты построчно для горизонтального расположения
    vector<vector<string>> cards;  // Каждая карта - массив из 6 строк

    for (int i = 0; i < hand.size(); i++) {
        vector<string> cardLines;
        string value = cardValueToString(hand[i].value);
        string suit = hand[i].suit;

        if (i == 0 && hideFirst) {
            // Скрытая карта
            cardLines.push_back(" _______");
            cardLines.push_back("|#######|");
            cardLines.push_back("|#######|");
            cardLines.push_back("|#######|");
            cardLines.push_back("|#######|");
            cardLines.push_back("|_______|");
        }
        else {
            // Открытая карта
            cardLines.push_back(" _______");
            cardLines.push_back("|       |");

            // Верхнее значение с мастью
            if (value.length() == 1) {
                cardLines.push_back("| " + value + suit + "    |");
            }
            else {
                cardLines.push_back("| " + value + suit + "   |");
            }

            cardLines.push_back("|       |");

            // Нижнее значение с мастью (справа)
            if (value.length() == 1) {
                cardLines.push_back("|    " + suit + value + " |");
            }
            else {
                cardLines.push_back("|   " + suit + value + " |");
            }

            cardLines.push_back("|_______|");
        }

        cards.push_back(cardLines);
    }

    // Выводим все карты горизонтально
    for (int line = 0; line < 6; line++) {
        for (int cardIndex = 0; cardIndex < cards.size(); cardIndex++) {
            cout << cards[cardIndex][line] << "  ";
        }
        cout << endl;
    }
}

// Функция для рисования одной карты
void drawSingleCard(Card card) {
    string value = cardValueToString(card.value);
    string suit = card.suit;

    cout << " _______" << endl;
    cout << "|       |" << endl;

    if (value.length() == 1) {
        cout << "| " << value << suit << "    |" << endl;
    }
    else {
        cout << "| " << value << suit << "   |" << endl;
    }

    cout << "|       |" << endl;

    if (value.length() == 1) {
        cout << "|    " << suit << value << " |" << endl;
    }
    else {
        cout << "|   " << suit << value << " |" << endl;
    }

    cout << "|_______|" << endl;
}

// Функция для подсчета очков
int calculateScore(vector<Card>& hand) {
    int score = 0;
    int aces = 0;

    for (int i = 0; i < hand.size(); i++) {
        score += hand[i].value;
        if (hand[i].value == 11) {
            aces++;
        }
    }

    // Если перебор и есть тузы, считаем туз как 1
    while (score > 21 && aces > 0) {
        score -= 10;
        aces--;
    }

    return score;
}

// ------------------ Анимация и звук для вытаскивания карты ------------------

// Проиграть звук (путь к wav-файлу). Если файл пустой — использует системный сигнал.
void playDrawSound(const string& wavPath = "") {
#ifdef _WIN32
    if (!wavPath.empty()) {
        PlaySoundA(wavPath.c_str(), NULL, SND_FILENAME | SND_ASYNC);
    }
    else {
        // короткий тон вместо файла
        Beep(800, 120);
    }
#else
    if (!wavPath.empty()) {
        // macOS: afplay, Linux: aplay (если установлены)
        string cmd = "afplay '" + wavPath + "' 2>/dev/null &";
        if (system(cmd.c_str()) != 0) {
            cmd = "aplay '" + wavPath + "' 2>/dev/null &";
            system(cmd.c_str());
        }
    }
    else {
        cout << '\a' << flush;
    }
#endif
}

// Анимация построчного «вытаскивания» карты: карта появляется строка за строкой с эффектом сдвига
void animateRevealCard(const Card& card, int startOffset = 40, int offsetStep = 6, int lineDelayMs = 60, int moveDelayMs = 40) {
    // Формируем строки карты (6 строк), как в вашем выводе
    string value = cardValueToString(card.value);
    string suit = card.suit;
    vector<string> cardLines;
    cardLines.push_back(" _______");
    cardLines.push_back("|       |");

    if (value.length() == 1) {
        cardLines.push_back("| " + value + suit + "    |");
    }
    else {
        cardLines.push_back("| " + value + suit + "   |");
    }

    cardLines.push_back("|       |");

    if (value.length() == 1) {
        cardLines.push_back("|    " + suit + value + " |");
    }
    else {
        cardLines.push_back("|   " + suit + value + " |");
    }

    cardLines.push_back("|_______|");

    // Эффект перемещения: уменьшаем отступ от startOffset до 0
    for (int offset = startOffset; offset >= 0; offset -= offsetStep) {
        // Рисуем карту построчно с текущим отступом
        for (int i = 0; i < (int)cardLines.size(); ++i) {
            // печатаем отступ пробелами
            for (int s = 0; s < offset; ++s) cout << ' ';
            cout << cardLines[i] << '\n';
            std::this_thread::sleep_for(std::chrono::milliseconds(lineDelayMs));
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(moveDelayMs));

        // Попытка "стереть" нарисованную карту: используем ANSI escape последовательности.
        // Они работают в большинстве современных терминалов (и Windows 10+, если включена поддержка).
        for (int i = 0; i < (int)cardLines.size(); ++i) {
            cout << "\x1B[A\x1B[2K"; // поднять курсор на строку и очистить ее
        }
    }

    // Финальная отрисовка (в статичной позиции)
    for (const auto& line : cardLines) {
        cout << line << '\n';
    }
}

// Удобная функция: взять карту из колоды, проиграть звук и анимированно показать, затем положить в руку
Card drawCardWithAnimation(vector<Card>& deck, vector<Card>& hand, const string& soundWav = "") {
    Card c = drawCard(deck);
    playDrawSound(soundWav);
    animateRevealCard(c);
    hand.push_back(c);
    return c;
}

// ------------------ Конец блока анимации/звука ------------------

int main() {
    setupConsole();  // Настройка кодировки
    srand(time(0));  // Инициализация генератора случайных чисел

    bool playAgain = true;

    while (playAgain) {
        cout << "\n========================================" << endl;
        cout << "          🎰 BLACKJACK 🎰" << endl;
        cout << "========================================" << endl;

        // Создаем и перемешиваем колоду
        vector<Card> deck = createDeck();
        shuffleDeck(deck);

        // Руки игрока и дилера
        vector<Card> playerHand;
        vector<Card> dealerHand;

        // Раздаем по 2 карты (с анимацией)
        cout << "\n--- РАЗДАЧА ---" << endl;
        drawCardWithAnimation(deck, playerHand, DRAW_SOUND);
        drawCardWithAnimation(deck, dealerHand, DRAW_SOUND);
        drawCardWithAnimation(deck, playerHand, DRAW_SOUND);
        drawCardWithAnimation(deck, dealerHand, DRAW_SOUND);

        // Показываем карты (у дилера одна скрыта)
        cout << "\n--- РАЗДАЧА ---" << endl;
        showHandWithCards(dealerHand, "ДИЛЕР", true);  // Скрываем первую карту
        showHandWithCards(playerHand, "ВЫ");
        cout << "\nВаши очки: " << calculateScore(playerHand) << endl;

        // Ход игрока
        bool playerBusted = false;  // Перебор у игрока

        while (true) {
            int playerScore = calculateScore(playerHand);

            // Проверка на Blackjack или перебор
            if (playerScore == 21) {
                cout << "\n🎉 BLACKJACK! У вас 21!" << endl;
                break;
            }
            if (playerScore > 21) {
                cout << "\n💥 ПЕРЕБОР! У вас " << playerScore << endl;
                playerBusted = true;
                break;
            }

            // Спрашиваем действие
            cout << "\n┌─────────────────────────────┐" << endl;
            cout << "│ [H] Взять карту (Hit)       │" << endl;
            cout << "│ [S] Остановиться (Stand)    │" << endl;
            cout << "└─────────────────────────────┘" << endl;
            cout << "Ваш выбор: ";
            char choice;
            cin >> choice;

            if (choice == 'h' || choice == 'H') {
                // Берем карту с анимацией и звуком
                Card newCard = drawCardWithAnimation(deck, playerHand, DRAW_SOUND);
                cout << "\nВы взяли карту:" << endl;
                drawSingleCard(newCard);

                showHandWithCards(playerHand, "ВЫ");
                cout << "\nВаши очки: " << calculateScore(playerHand) << endl;
            }
            else {
                // Остановились
                break;
            }
        }

        // Ход дилера (только если игрок не перебрал)
        if (!playerBusted) {
            cout << "\n--- ХОД ДИЛЕРА ---" << endl;
            showHandWithCards(dealerHand, "ДИЛЕР");  // Показываем все карты
            cout << "\nОчки дилера: " << calculateScore(dealerHand) << endl;

            // Дилер берет карты до 17
            while (calculateScore(dealerHand) < 17) {
                cout << "\nДилер берет карту..." << endl;
                Card newCard = drawCardWithAnimation(deck, dealerHand, DRAW_SOUND);

                showHandWithCards(dealerHand, "ДИЛЕР");
                cout << "\nОчки дилера: " << calculateScore(dealerHand) << endl;
            }

            // Определяем победителя
            int playerScore = calculateScore(playerHand);
            int dealerScore = calculateScore(dealerHand);

            cout << "\n========================================" << endl;
            cout << "             РЕЗУЛЬТАТ" << endl;
            cout << "========================================" << endl;
            cout << "Ваши очки:     " << playerScore << endl;
            cout << "Очки дилера:   " << dealerScore << endl;
            cout << "----------------------------------------" << endl;

            if (dealerScore > 21) {
                cout << "💥 Дилер перебрал! ВЫ ВЫИГРАЛИ! 🎉" << endl;
            }
            else if (playerScore > dealerScore) {
                cout << "🎉 ВЫ ВЫИГРАЛИ!" << endl;
            }
            else if (playerScore < dealerScore) {
                cout << "😞 Дилер выиграл." << endl;
            }
            else {
                cout << "🤝 НИЧЬЯ!" << endl;
            }
        }
        else {
            cout << "\n========================================" << endl;
            cout << "😞 Вы проиграли из-за перебора." << endl;
            cout << "========================================" << endl;
        }

        // Спрашиваем, играть ли еще
        cout << "\n┌─────────────────────────────┐" << endl;
        cout << "│ Играть еще?                 │" << endl;
        cout << "│ [Y] Да   [N] Нет            │" << endl;
        cout << "└─────────────────────────────┘" << endl;
        cout << "Ваш выбор: ";
        char again;
        cin >> again;
        if (again != 'y' && again != 'Y') {
            playAgain = false;
        }
    }

    cout << "\n========================================" << endl;
    cout << "     Спасибо за игру! 👋" << endl;
    cout << "========================================" << endl;
    return 0;
}