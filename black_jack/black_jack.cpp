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

const string DRAW_SOUND = "get_card.wav"; // поместите get_card.wav рядом с .exe
const string SOUND_WIN = "win.wav";
const string SOUND_LOSE = "lose.wav";
const string SOUND_WIN_BLACK_JACK = "win_black_jack";

// ANSI-коды цветов
const string ANSI_BLACK = "\x1B[30m";
const string ANSI_RESET = "\x1B[0m";
const string ANSI_RED = "\x1B[31m";
const string ANSI_WHITE = "\x1B[37m";
const string ANSI_BLUE_BG = "\x1B[44m";
const string ANSI_BRIGHT_WHITE = "\x1B[97m";
const string ANSI_WHITE_BG = "\x1B[47m";

struct Card {
    int value;      // 2-11 (11 = туз)
    string suit;    // ♠ ♥ ♦ ♣
};

void printBlackjack() {
    // ASCII-арт надпись BLACKJACK с эмодзи
    cout << "\n";
    cout << "🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰" << endl;
    cout << ANSI_RED << "██████╗ ██╗      █████╗  ██████╗██╗  ██╗ " << ANSI_RESET << "      ██╗ █████╗  ██████╗██╗  ██╗" << endl;
    cout << ANSI_RED << "██╔══██╗██║     ██╔══██╗██╔════╝██║ ██╔╝ " << ANSI_RESET << "      ██║██╔══██╗██╔════╝██║ ██╔╝" << endl;
    cout << ANSI_RED << "██████╔╝██║     ███████║██║     █████╔╝  " << ANSI_RESET << "      ██║███████║██║     █████╔╝ " << endl;
    cout << ANSI_RED << "██╔══██╗██║     ██╔══██║██║     ██╔═██╗  " << ANSI_RESET << " ██   ██║██╔══██║██║     ██╔═██╗ " << endl;
    cout << ANSI_RED << "██████╔╝███████╗██║  ██║╚██████╗██║  ██╗ " << ANSI_RESET << " ╚█████╔╝██║  ██║╚██████╗██║  ██╗" << endl;
    cout << ANSI_RED << "╚═════╝ ╚══════╝╚═╝  ╚═╝ ╚═════╝╚═╝  ╚═╝ " << ANSI_RESET << "  ╚════╝ ╚═╝  ╚═╝ ╚═════╝╚═╝  ╚═╝" << endl;
    cout << "\n";
    cout << "🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰" << endl;
    cout << "\n";
}

void setupConsole() {
#ifdef _WIN32
    // включаем UTF-8 для консоли Windows
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // включаем виртуальные терминальные последовательности (VT) для ANSI-цветов
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif
}

vector<Card> createDeck() {
    // создаём колоду из 52 карт
    vector<Card> deck;
    string suits[] = { "♠", "♥", "♦", "♣" };
    for (int i = 0; i < 4; ++i) {
        for (int j = 2; j <= 10; ++j) deck.push_back({ j, suits[i] });
        for (int k = 0; k < 3; ++k) deck.push_back({ 10, suits[i] }); // J,Q,K = 10
        deck.push_back({ 11, suits[i] }); // туз
    }
    return deck;
}

void shuffleDeck(vector<Card>& deck) {
    // простая перемешивашка (можно заменить на Fisher-Yates)
    for (size_t i = 0; i < deck.size(); ++i) {
        size_t j = rand() % deck.size();
        swap(deck[i], deck[j]);
    }
}

Card drawCard(vector<Card>& deck) {
    // взять карту с конца колоды; если колода пуста — создать новую
    if (deck.empty()) {
        cout << "Колода закончилась! Создаем новую..." << endl;
        deck = createDeck();
        shuffleDeck(deck);
    }
    Card c = deck.back();
    deck.pop_back();
    return c;
}

string cardValueToString(int value) {
    return (value == 11) ? "A" : to_string(value);
}

// выравнивание строки до ширины width
string pad(const string& s, int width, bool left = true) {
    if ((int)s.size() >= width) return s.substr(0, width);
    int padLen = width - (int)s.size();
    if (left) return s + string(padLen, ' ');
    else return string(padLen, ' ') + s;
}

int calculateScore(vector<Card>& hand) {
    // считаем очки с учетом тузов (11 или 1)
    int score = 0, aces = 0;
    for (auto& c : hand) {
        score += c.value;
        if (c.value == 11) ++aces;
    }
    while (score > 21 && aces > 0) { score -= 10; --aces; }
    return score;
}

// Функция для получения цвета масти
string getSuitColor(const string& suit) {
    if (suit == "♥" || suit == "♦") {
        return ANSI_RED;  // Красный для червей и бубен
    }
    else {
        return "\x1B[30m";  // Черный для пик и треф (ANSI_BLACK)
    }
}

// ---------------- звук и анимация ----------------

void playSound(const string& wavPath = "") {
    // проигрываем звук взятия карты
#ifdef _WIN32
    if (!wavPath.empty()) PlaySoundA(wavPath.c_str(), NULL, SND_FILENAME | SND_ASYNC);
    else Beep(900, 80); // если нет файла — короткий системный тон
#else
    if (!wavPath.empty()) {
        // пытаемся вызвать afplay (macOS) или aplay (Linux)
        string cmd = "afplay '" + wavPath + "' 2>/dev/null &";
        if (system(cmd.c_str()) != 0) {
            cmd = "aplay '" + wavPath + "' 2>/dev/null &";
            system(cmd.c_str());
        }
    }
    else cout << '\a' << flush;
#endif
}

// строим строки для лицевой стороны карты (без рамок)
vector<string> buildCardLinesPlain(const Card& card) {
    string v = cardValueToString(card.value), s = card.suit;
    vector<string> lines;
    lines.push_back("         ");
    lines.push_back("         ");
    if (v.length() == 1) lines.push_back("  " + v + s + "     ");
    else lines.push_back("  " + v + s + "    ");
    lines.push_back("         ");
    if (v.length() == 1) lines.push_back("     " + s + v + "  ");
    else lines.push_back("    " + s + v + "  ");
    lines.push_back("         ");
    return lines;
}

// строим строки для рубашки карты (без рамок)
vector<string> buildBackLinesPlain() {
    return {
        "/////////",
        "/////////",
        "/////////",
        "/////////",
        "/////////",
        "/////////",
    };
}

// окрашиваем одну строку карты: suit и value -> цвет; back -> полностью синяя
string colorizeLine(const string& ln, const string& suit, const string& value, bool isBack) {
    if (isBack) {
        // Рубашка карты: полностью синяя
        string out;
        for (size_t i = 0; i < ln.size(); ++i) {
            char c = ln[i];
            out += ANSI_BLUE_BG + " ";
            out += ANSI_RESET;
        }
        return out;
    }
    else {
        // Лицевая карта: белый фон + черный текст + цветные масти
        string color = getSuitColor(suit);
        string out;

        for (size_t i = 0; i < ln.size(); ++i) {
            // Проверяем, начинается ли здесь масть (UTF-8, 3 байта)
            if (i + 2 < ln.size()) {
                string checkSuit = ln.substr(i, 3);
                if (checkSuit == suit) {
                    // Масть - применяем цвет масти
                    out += ANSI_WHITE_BG + color + suit + ANSI_RESET;
                    i += 2; // пропускаем оставшиеся байты UTF-8
                    continue;
                }
            }

            // Обычный символ (цифры, буквы, пробелы) - черный на белом
            out += ANSI_WHITE_BG + ANSI_BLACK;
            out.push_back(ln[i]);
            out += ANSI_RESET;
        }

        return out;
    }
}

// анимация: карта «въезжает» слева (уменьшаем отступ) и быстро рисуется
// suit/value передаются для правильного окрашивания; isBack = true для рубашки
void animateRevealLines(const vector<string>& linesPlain, const string& suit = "", const string& value = "", bool isBack = false,
    int startOffset = 24, int offsetStep = 6, int lineDelayMs = 20, int moveDelayMs = 20)
{
    for (int offset = startOffset; offset >= 0; offset -= offsetStep) {
        for (const string& lnPlain : linesPlain) {
            string lnColored = colorizeLine(lnPlain, suit, value, isBack);
            cout << string(offset, ' ') << lnColored << '\n';
            this_thread::sleep_for(chrono::milliseconds(lineDelayMs));
        }
        this_thread::sleep_for(chrono::milliseconds(moveDelayMs));
        // стираем нарисованное с помощью ANSI-последовательностей (если терминал поддерживает)
        for (int i = 0; i < (int)linesPlain.size(); ++i) cout << "\x1B[A\x1B[2K";
    }
    // окончательная отрисовка без отступа (окрашенная)
    for (const string& lnPlain : linesPlain) {
        cout << colorizeLine(lnPlain, suit, value, isBack) << '\n';
    }
}

void animateRevealCard(const Card& card) {
    vector<string> lines = buildCardLinesPlain(card);
    animateRevealLines(lines, card.suit, cardValueToString(card.value), false, 18, 4, 15, 15);
}

void animateRevealBack() {
    vector<string> lines = buildBackLinesPlain();
    animateRevealLines(lines, "", "", true, 18, 4, 12, 12);
}

// Вспомогательная структура для визуализации руки (чтобы знать suit/value у каждой карты)
struct CardVisual {
    vector<string> linesPlain;
    string suit;
    string value;
    bool isBack;
};

void showHandWithCards(vector<Card>& hand, const string& playerName, bool hideFirst = false) {
    // показываем все карты в руке в горизонтальном виде с цветами
    cout << "\n" << playerName << ":" << endl;
    vector<CardVisual> cards;
    for (size_t i = 0; i < hand.size(); ++i) {
        if (i == 0 && hideFirst) {
            cards.push_back({ buildBackLinesPlain(), "", "", true });
        }
        else {
            cards.push_back({ buildCardLinesPlain(hand[i]), hand[i].suit, cardValueToString(hand[i].value), false });
        }
    }
    // выводим по строкам для горизонтального расположения, вставляя цвета при печати
    for (int line = 0; line < 6; ++line) {
        for (size_t ci = 0; ci < cards.size(); ++ci) {
            const CardVisual& cv = cards[ci];
            string out = colorizeLine(cv.linesPlain[line], cv.suit, cv.value, cv.isBack);
            cout << out << "   ";  // 3 пробела между картами
        }
        cout << endl;
    }
}

void drawSingleCard(Card card) {
    // отрисовка одной карты в столбец (окрашиваем)
    vector<string> lines = buildCardLinesPlain(card);
    for (const string& ln : lines) cout << colorizeLine(ln, card.suit, cardValueToString(card.value), false) << '\n';
}

Card drawCardWithAnimation(vector<Card>& deck, vector<Card>& hand, const string& soundWav = "") {
    // взять карту, проиграть звук и показать лицом
    Card c = drawCard(deck);
    playSound(soundWav);
    animateRevealCard(c);
    hand.push_back(c);
    return c;
}

Card drawBackCardWithAnimation(vector<Card>& deck, vector<Card>& hand, const string& soundWav = "") {
    // взять карту, проиграть звук и показать рубашкой (скрыть)
    Card c = drawCard(deck);
    playSound(soundWav);
    animateRevealBack();
    hand.push_back(c);
    return c;
}

// ---------------- main ----------------

int main() {
    setupConsole();
    printBlackjack();
    srand((unsigned)time(0));

    bool playAgain = true;
    while (playAgain) {
        cout << "\n========================================" << endl;
        cout << "          🎰 BLACKJACK 🎰" << endl;
        cout << "========================================" << endl;

        vector<Card> deck = createDeck();
        shuffleDeck(deck);

        vector<Card> playerHand, dealerHand;

        cout << "\n--- РАЗДАЧА ---" << endl;
        // начальная раздача: игрок, дилер(скрытая), игрок, дилер(открытая)
        cout << "\n→ Карта игроку:" << endl;
        drawCardWithAnimation(deck, playerHand, DRAW_SOUND);     // первая карта игрока
        cout << "\n→ Карта дилеру (скрыта):" << endl;
        drawBackCardWithAnimation(deck, dealerHand, DRAW_SOUND); // первая карта дилера (скрыта)
        cout << "\n→ Карта игроку:" << endl;
        drawCardWithAnimation(deck, playerHand, DRAW_SOUND);     // вторая карта игрока
        cout << "\n→ Карта дилеру:" << endl;
        drawCardWithAnimation(deck, dealerHand, DRAW_SOUND);     // вторая карта дилера (открыта)

        showHandWithCards(dealerHand, "ДИЛЕР", true); // показываем с одной скрытой
        showHandWithCards(playerHand, "ВЫ");
        cout << "\nВаши очки: " << calculateScore(playerHand) << endl;

        bool playerBusted = false;
        while (true) {
            int playerScore = calculateScore(playerHand);
            if (playerScore == 21) { 
                cout << "\n🎉 BLACKJACK! У вас 21!" << endl; break; 
                playSound(SOUND_WIN_BLACK_JACK);
            }
            if (playerScore > 21) { 
                cout << "\n💥 ПЕРЕБОР! У вас " << playerScore << endl; playerBusted = true; break; 
                playSound(SOUND_LOSE);
            }

            cout << "\n┌─────────────────────────────┐" << endl;
            cout << "│ [H] Взять карту (Hit)       │" << endl;
            cout << "│ [S] Остановиться (Stand)    │" << endl;
            cout << "└─────────────────────────────┘" << endl;
            cout << "Ваш выбор: ";
            char choice; cin >> choice;
            if (choice == 'h' || choice == 'H') {
                Card newCard = drawCardWithAnimation(deck, playerHand, DRAW_SOUND);
                cout << "\nВы взяли карту:" << endl;
                drawSingleCard(newCard);
                showHandWithCards(playerHand, "ВЫ");
                cout << "\nВаши очки: " << calculateScore(playerHand) << endl;
            }
            else break;
        }

        if (!playerBusted) {
            cout << "\n--- ХОД ДИЛЕРА ---" << endl;
            showHandWithCards(dealerHand, "ДИЛЕР"); // показываем обе карты
            cout << "\nОчки дилера: " << calculateScore(dealerHand) << endl;
            while (calculateScore(dealerHand) < 17) {
                cout << "\nДилер берет карту..." << endl;
                Card newCard = drawCardWithAnimation(deck, dealerHand, DRAW_SOUND);
                showHandWithCards(dealerHand, "ДИЛЕР");
                cout << "\nОчки дилера: " << calculateScore(dealerHand) << endl;
            }
            int ps = calculateScore(playerHand), ds = calculateScore(dealerHand);
            cout << "\n========================================" << endl;
            cout << "             РЕЗУЛЬТАТ" << endl;
            cout << "========================================" << endl;
            cout << "Ваши очки:     " << ps << endl;
            cout << "Очки дилера:   " << ds << endl;
            cout << "----------------------------------------" << endl;

            if (ds > 21) {
                cout << "💥 Дилер перебрал! ВЫ ВЫИГРАЛИ! 🎉" << endl;
                // Проверяем, выиграл ли игрок с 21 очком
                if (ps == 21) {
                    playSound(SOUND_WIN_BLACK_JACK); // Специальный звук для выигрыша с блэкджеком
                }
                else {
                    playSound(SOUND_WIN); // Обычный звук победы
                }
            }
            else if (ps > ds) {
                cout << "🎉 ВЫ ВЫИГРАЛИ!" << endl;
                // Проверяем, выиграл ли игрок с 21 очком
                if (ps == 21) {
                    playSound(SOUND_WIN_BLACK_JACK); // Специальный звук для выигрыша с блэкджеком
                }
                else {
                    playSound(SOUND_WIN); // Обычный звук победы
                }
            }
            else if (ps < ds) {
                cout << "😞 Дилер выиграл." << endl;
                playSound(SOUND_LOSE);
            }
            else cout << "🤝 НИЧЬЯ!" << endl;

        }
        else {
            cout << "\n========================================" << endl;
            cout << "😞 Вы проиграли из-за перебора." << endl;
            cout << "========================================" << endl;
            playSound(SOUND_LOSE);
        }

        cout << "\n┌─────────────────────────────┐" << endl;
        cout << "│ Играть еще?                 │" << endl;
        cout << "│ [Y] Да   [N] Нет            │" << endl;
        cout << "└─────────────────────────────┘" << endl;
        cout << "Ваш выбор: ";
        char again; cin >> again;
        if (again != 'y' && again != 'Y') playAgain = false;
    }

    cout << "\n========================================" << endl;
    cout << "     Спасибо за игру! 👋" << endl;
    cout << "========================================" << endl;
    return 0;
}