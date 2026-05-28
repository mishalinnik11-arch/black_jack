#include <iostream>
#include <limits>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
#include <thread>
#include <chrono>
#include <fstream>
#include <iomanip>


#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")
#endif

const std::string DRAW_SOUND = "get_card.wav"; // поместите get_card.wav рядом с .exe
const std::string SOUND_WIN = "win.wav";
const std::string SOUND_LOSE = "lose.wav";
const std::string SOUND_WIN_BLACK_JACK = "win_black_jack";

// ANSI-коды цветов
const std::string ANSI_BIRCH = "\x1B[38;2;180;220;170m"; // "березовый" цвет (RGB)
const std::string ANSI_BLACK = "\x1B[30m";                // черный цвет текста
const std::string ANSI_RESET = "\x1B[0m";                 // сброс всех стилей и цветов
const std::string ANSI_RED = "\x1B[31m";                  // красный цвет текста
const std::string ANSI_WHITE = "\x1B[37m";                // белый цвет текста
const std::string ANSI_BLUE_BG = "\x1B[44m";              // синий цвет фона
const std::string ANSI_BRIGHT_WHITE = "\x1B[97m";         // ярко-белый цвет текста
const std::string ANSI_WHITE_BG = "\x1B[47m";             // белый цвет фона
const std::string ANSI_CYAN = "\x1B[36m";                 // голубой (циан) цвет текста

// Структура для хранения статистики игрока
struct PlayerStats {
    int totalWins = 0;
    int totalGames = 0;
    int currentWinStreak = 0;
    int maxWinStreak = 0;
    int blackjackWins = 0;
    int consecutiveBlackjacks = 0;
    bool firstWinAchieved = false;
    bool blackjackFirstDealAchieved = false;
    bool winStreak4Achieved = false;
    bool winStreak8Achieved = false;
    bool doubleBlackjackAchieved = false;
};

// Функция для сохранения статистики в файл
void saveStats(const PlayerStats& stats) {
    std::ofstream file("blackjack_stats.dat", std::ios::binary);
    if (file.is_open()) {
        file.write(reinterpret_cast<const char*>(&stats), sizeof(PlayerStats));
        file.close();
    }
}

// Функция для загрузки статистики из файла
PlayerStats loadStats() {
    PlayerStats stats;
    std::ifstream file("blackjack_stats.dat", std::ios::binary);
    if (file.is_open()) {
        file.read(reinterpret_cast<char*>(&stats), sizeof(PlayerStats));
        file.close();
    }
    return stats;
}

// Функция для отображения разблокированного достижения
void showAchievement(const std::string& name, const std::string& description) {
    std::cout << "\n";
    std::cout << "🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆" << std::endl;
    std::cout << ANSI_CYAN << "        ✨ ДОСТИЖЕНИЕ РАЗБЛОКИРОВАНО! ✨" << ANSI_RESET << std::endl;
    std::cout << "🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆" << std::endl;
    std::cout << "\n   📜 " << ANSI_BRIGHT_WHITE << name << ANSI_RESET << std::endl;
    std::cout << "   " << description << std::endl;
    std::cout << "\n🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆🏆\n" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
}

// Функция для проверки и выдачи достижений
void checkAchievements(PlayerStats& stats, bool wonGame, bool isBlackjack, bool isFirstDeal) {
    // 1. Новичок — выиграть первую партию
    if (wonGame && stats.totalWins == 1 && !stats.firstWinAchieved) {
        stats.firstWinAchieved = true;
        showAchievement("Новичок", "Выиграйте первую партию");
        saveStats(stats);
    }

    // 2. Везунчик — блэкджек с первой раздачи
    if (wonGame && isBlackjack && isFirstDeal && !stats.blackjackFirstDealAchieved) {
        stats.blackjackFirstDealAchieved = true;
        showAchievement("Везунчик", "Выиграйте, набрав 21 очко с первой раздачи");
        saveStats(stats);
    }

    // 3. Серийный победитель I — 4 победы подряд
    if (wonGame && stats.currentWinStreak == 4 && !stats.winStreak4Achieved) {
        stats.winStreak4Achieved = true;
        showAchievement("Серийный победитель I", "Выиграйте 4 партии подряд");
        saveStats(stats);
    }

    // 4. Серийный победитель II — 8 побед подряд
    if (wonGame && stats.currentWinStreak == 8 && !stats.winStreak8Achieved) {
        stats.winStreak8Achieved = true;
        showAchievement("Серийный победитель II", "Выиграйте 8 партий подряд");
        saveStats(stats);
    }

    // 5. Комбо-раздача — 2 блэкджека подряд
    if (wonGame && isBlackjack && stats.consecutiveBlackjacks == 2 && !stats.doubleBlackjackAchieved) {
        stats.doubleBlackjackAchieved = true;
        showAchievement("Комбо-раздача", "Получите блэкджек 2 раза подряд");
        saveStats(stats);
    }
}

// Функция для отображения всех достижений
void showAllAchievements(const PlayerStats& stats) {
    std::cout << "\n╔════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║          🏆 ДОСТИЖЕНИЯ И РЕКОРДЫ 🏆                   ║" << std::endl;
    std::cout << "╠════════════════════════════════════════════════════════╣" << std::endl;
    std::cout << "║                                                       ║ " << std::endl;
    std::cout << "║  📊 СТАТИСТИКА:                                        ║" << std::endl;
    std::cout << "║     Всего игр: " << std::left << std::setw(37) << stats.totalGames << "   ║" << std::endl;
    std::cout << "║     Побед: " << std::left << std::setw(41) << stats.totalWins << "  ║" << std::endl;
    std::cout << "║     Текущая серия побед: " << std::left << std::setw(27) << stats.currentWinStreak << "   ║" << std::endl;
    std::cout << "║     Лучшая серия побед: " << std::left << std::setw(28) << stats.maxWinStreak << "   ║" << std::endl;
    std::cout << "║     Блэкджеков: " << std::left << std::setw(36) << stats.blackjackWins << "  ║" << std::endl;
    std::cout << "║                                                        ║" << std::endl;
    std::cout << "╠════════════════════════════════════════════════════════╣" << std::endl;
    std::cout << "║  🎖️  ДОСТИЖЕНИЯ:                                      ║ " << std::endl;
    std::cout << "║                                                        ║" << std::endl;

    // Достижение 1
    if (stats.firstWinAchieved) {
        std::cout << "║  ✅ Новичок                                            ║" << std::endl;
        std::cout << "║     Выиграть первую партию                            ║" << std::endl;
    }
    else {
        std::cout << "║  🔒 Новичок                                            ║" << std::endl;
        std::cout << "║     Выиграть первую партию                            ║" << std::endl;
    }
    std::cout << "║                                                        ║" << std::endl;

    // Достижение 2
    if (stats.blackjackFirstDealAchieved) {
        std::cout << "║  ✅ Везунчик                                           ║" << std::endl;
        std::cout << "║     Выиграть с блэкджеком с первой раздачи            ║" << std::endl;
    }
    else {
        std::cout << "║  🔒 Везунчик                                           ║" << std::endl;
        std::cout << "║     Выиграть с блэкджеком с первой раздачи            ║" << std::endl;
    }
    std::cout << "║                                                        ║" << std::endl;

    // Достижение 3
    if (stats.winStreak4Achieved) {
        std::cout << "║  ✅ Серийный победитель I                              ║" << std::endl;
        std::cout << "║     Выиграть 4 партии подряд                          ║" << std::endl;
    }
    else {
        std::cout << "║  🔒 Серийный победитель I                              ║" << std::endl;
        std::cout << "║     Выиграть 4 партии подряд                          ║" << std::endl;
    }
    std::cout << "║                                                        ║" << std::endl;

    // Достижение 4
    if (stats.winStreak8Achieved) {
        std::cout << "║  ✅ Серийный победитель II                             ║" << std::endl;
        std::cout << "║     Выиграть 8 партий подряд                          ║" << std::endl;
    }
    else {
        std::cout << "║  🔒 Серийный победитель II                             ║" << std::endl;
        std::cout << "║     Выиграть 8 партий подряд                          ║" << std::endl;
    }
    std::cout << "║                                                        ║" << std::endl;

    // Достижение 5
    if (stats.doubleBlackjackAchieved) {
        std::cout << "║  ✅ Комбо-раздача                                      ║" << std::endl;
        std::cout << "║     Получить блэкджек 2 раза подряд                   ║" << std::endl;
    }
    else {
        std::cout << "║  🔒 Комбо-раздача                                      ║" << std::endl;
        std::cout << "║     Получить блэкджек 2 раза подряд                   ║" << std::endl;
    }
    std::cout << "║                                                        ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════════════════╝" << std::endl;
}

struct Card {
    int value;      // 2-11 (11 = туз)
    std::string suit;    // ♠ ♥ ♦ ♣
};

void printMenu() {
    std::cout << R"ASCII(


choose game: )ASCII";
}

void printBlackjack() {
    // ASCII-арт надпись BLACKJACK с эмодзи
    std::cout << "\n";
    std::cout << "🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰" << std::endl;
    std::cout << ANSI_CYAN << "██████╗ ██╗      █████╗  ██████╗██╗  ██╗ " << ANSI_RESET << "      ██╗ █████╗  ██████╗██╗  ██╗" << std::endl;
    std::cout << ANSI_CYAN << "██╔══██╗██║     ██╔══██╗██╔════╝██║ ██╔╝ " << ANSI_RESET << "      ██║██╔══██╗██╔════╝██║ ██╔╝" << std::endl;
    std::cout << ANSI_CYAN << "██████╔╝██║     ███████║██║     █████╔╝  " << ANSI_RESET << "      ██║███████║██║     █████╔╝ " << std::endl;
    std::cout << ANSI_CYAN << "██╔══██╗██║     ██╔══██║██║     ██╔═██╗  " << ANSI_RESET << " ██   ██║██╔══██║██║     ██╔═██╗ " << std::endl;
    std::cout << ANSI_CYAN << "██████╔╝███████╗██║  ██║╚██████╗██║  ██╗ " << ANSI_RESET << " ╚█████╔╝██║  ██║╚██████╗██║  ██╗" << std::endl;
    std::cout << ANSI_CYAN << "╚═════╝ ╚══════╝╚═╝  ╚═╝ ╚═════╝╚═╝  ╚═╝ " << ANSI_RESET << "  ╚════╝ ╚═╝  ╚═╝ ╚═════╝╚═╝  ╚═╝" << std::endl;
    std::cout << "\n";
    std::cout << "🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰🎰" << std::endl;
    std::cout << "\n";
}

void printMenuArt() {
    std::cout << "\n";
    std::cout << "🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿\n";
    std::cout << ANSI_BIRCH << "           ███╗   ███╗███████╗███╗   ██╗██╗   ██╗" << ANSI_RESET << "\n";
    std::cout << ANSI_BIRCH << "           ████╗ ████║██╔════╝████╗  ██║██║   ██║" << ANSI_RESET << "\n";
    std::cout << ANSI_BIRCH << "           ██╔████╔██║█████╗  ██╔██╗ ██║██║   ██║" << ANSI_RESET << "\n";
    std::cout << ANSI_BIRCH << "           ██║╚██╔╝██║██╔══╝  ██║╚██╗██║██║   ██║" << ANSI_RESET << "\n";
    std::cout << ANSI_BIRCH << "           ██║ ╚═╝ ██║███████╗██║ ╚████║╚██████╔╝" << ANSI_RESET << "\n";
    std::cout << ANSI_BIRCH << "           ╚═╝     ╚═╝╚══════╝╚═╝  ╚═══╝ ╚═════╝ " << ANSI_RESET << "\n";
    std::cout << "🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿🌿\n\n";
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

std::vector<Card> createDeck() {
    // создаём колоду из 52 карт
    std::vector<Card> deck;
    std::string suits[] = { "♠", "♥", "♦", "♣" };
    for (int i = 0; i < 4; ++i) {
        for (int j = 2; j <= 10; ++j) deck.push_back({ j, suits[i] });
        for (int k = 0; k < 3; ++k) deck.push_back({ 10, suits[i] }); // J,Q,K = 10
        deck.push_back({ 11, suits[i] }); // туз
    }
    return deck;
}

void shuffleDeck(std::vector<Card>& deck) {
    // простая перемешивашка (можно заменить на Fisher-Yates)
    for (std::size_t i = 0; i < deck.size(); ++i) {
        std::size_t j = std::rand() % deck.size();
        std::swap(deck[i], deck[j]);
    }
}

Card drawCard(std::vector<Card>& deck) {
    // взять карту с конца колоды; если колода пуста — создать новую
    if (deck.empty()) {
        std::cout << "Колода закончилась! Создаем новую..." << std::endl;
        deck = createDeck();
        shuffleDeck(deck);
    }
    Card c = deck.back();
    deck.pop_back();
    return c;
}

std::string cardValueToString(int value) {
    return (value == 11) ? "A" : std::to_string(value);
}

// выравнивание строки до ширины width
std::string pad(const std::string& s, int width, bool left = true) {
    if ((int)s.size() >= width) return s.substr(0, width);
    int padLen = width - (int)s.size();
    if (left) return s + std::string(padLen, ' ');
    else return std::string(padLen, ' ') + s;
}

int calculateScore(std::vector<Card>& hand) {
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
std::string getSuitColor(const std::string& suit) {
    if (suit == "♥" || suit == "♦") {
        return ANSI_RED;  // Красный для червей и бубен
    }
    else {
        return "\x1B[30m";  // Черный для пик и треф (ANSI_BLACK)
    }
}

// ---------------- звук и анимация ----------------

void playSound(const std::string& wavPath = "") {
    // проигрываем звук взятия карты
#ifdef _WIN32
    if (!wavPath.empty()) PlaySoundA(wavPath.c_str(), NULL, SND_FILENAME | SND_ASYNC);
    else Beep(900, 80); // если нет файла — короткий системный тон
#else
    if (!wavPath.empty()) {
        // пытаемся вызвать afplay (macOS) или aplay (Linux)
        std::string cmd = "afplay '" + wavPath + "' 2>/dev/null &";
        if (std::system(cmd.c_str()) != 0) {
            cmd = "aplay '" + wavPath + "' 2>/dev/null &";
            std::system(cmd.c_str());
        }
    }
    else std::cout << '\a' << std::flush;
#endif
}

// строим строки для лицевой стороны карты (без рамок)
std::vector<std::string> buildCardLinesPlain(const Card& card) {
    std::string v = cardValueToString(card.value), s = card.suit;
    std::vector<std::string> lines;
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
std::vector<std::string> buildBackLinesPlain() {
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
std::string colorizeLine(const std::string& ln, const std::string& suit, const std::string& value, bool isBack) {
    if (isBack) {
        // Рубашка карты: полностью синяя
        std::string out;
        for (std::size_t i = 0; i < ln.size(); ++i) {
            char c = ln[i];
            out += ANSI_BLUE_BG + " ";
            out += ANSI_RESET;
        }
        return out;
    }
    else {
        // Лицевая карта: белый фон + черный текст + цветные масти
        std::string color = getSuitColor(suit);
        std::string out;

        for (std::size_t i = 0; i < ln.size(); ++i) {
            // Проверяем, начинается ли здесь масть (UTF-8, 3 байта)
            if (i + 2 < ln.size()) {
                std::string checkSuit = ln.substr(i, 3);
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
void animateRevealLines(const std::vector<std::string>& linesPlain, const std::string& suit = "", const std::string& value = "", bool isBack = false,
    int startOffset = 24, int offsetStep = 6, int lineDelayMs = 20, int moveDelayMs = 20)
{
    for (int offset = startOffset; offset >= 0; offset -= offsetStep) {
        for (const std::string& lnPlain : linesPlain) {
            std::string lnColored = colorizeLine(lnPlain, suit, value, isBack);
            std::cout << std::string(offset, ' ') << lnColored << '\n';
            std::this_thread::sleep_for(std::chrono::milliseconds(lineDelayMs));
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(moveDelayMs));
        // стираем нарисованное с помощью ANSI-последовательностей (если терминал поддерживает)
        for (int i = 0; i < (int)linesPlain.size(); ++i) std::cout << "\x1B[A\x1B[2K";
    }
    // окончательная отрисовка без отступа (окрашенная)
    for (const std::string& lnPlain : linesPlain) {
        std::cout << colorizeLine(lnPlain, suit, value, isBack) << '\n';
    }
}

void animateRevealCard(const Card& card) {
    std::vector<std::string> lines = buildCardLinesPlain(card);
    animateRevealLines(lines, card.suit, cardValueToString(card.value), false, 18, 4, 15, 15);
}

void animateRevealBack() {
    std::vector<std::string> lines = buildBackLinesPlain();
    animateRevealLines(lines, "", "", true, 18, 4, 12, 12);
}

// Вспомогательная структура для визуализации руки (чтобы знать suit/value у каждой карты)
struct CardVisual {
    std::vector<std::string> linesPlain;
    std::string suit;
    std::string value;
    bool isBack;
};

void showHandWithCards(std::vector<Card>& hand, const std::string& playerName, bool hideFirst = false) {
    // показываем все карты в руке в горизонтальном виде с цветами
    std::cout << "\n" << playerName << ":" << std::endl;
    std::vector<CardVisual> cards;
    for (std::size_t i = 0; i < hand.size(); ++i) {
        if (i == 0 && hideFirst) {
            cards.push_back({ buildBackLinesPlain(), "", "", true });
        }
        else {
            cards.push_back({ buildCardLinesPlain(hand[i]), hand[i].suit, cardValueToString(hand[i].value), false });
        }
    }
    // выводим по строкам для горизонтального расположения, вставляя цвета при печати
    for (int line = 0; line < 6; ++line) {
        for (std::size_t ci = 0; ci < cards.size(); ++ci) {
            const CardVisual& cv = cards[ci];
            std::string out = colorizeLine(cv.linesPlain[line], cv.suit, cv.value, cv.isBack);
            std::cout << out << "   ";  // 3 пробела между картами
        }
        std::cout << std::endl;
    }
}

void drawSingleCard(Card card) {
    // отрисовка одной карты в столбец (окрашиваем)
    std::vector<std::string> lines = buildCardLinesPlain(card);
    for (const std::string& ln : lines) std::cout << colorizeLine(ln, card.suit, cardValueToString(card.value), false) << '\n';
}

Card drawCardWithAnimation(std::vector<Card>& deck, std::vector<Card>& hand, const std::string& soundWav = "") {
    // взять карту, проиграть звук и показать лицом
    Card c = drawCard(deck);
    playSound(soundWav);
    animateRevealCard(c);
    hand.push_back(c);
    return c;
}

Card drawBackCardWithAnimation(std::vector<Card>& deck, std::vector<Card>& hand, const std::string& soundWav = "") {
    // взять карту, проиграть звук и показать рубашкой (скрыть)
    Card c = drawCard(deck);
    playSound(soundWav);
    animateRevealBack();
    hand.push_back(c);
    return c;
}

void allMenu(PlayerStats& stats) {
    while (true) {
        printMenuArt();
        std::cout << "1) Играть\n";
        std::cout << "2) Правила игры\n";
        std::cout << "3) Рекорды и достижения\n";
        std::cout << "4) Выход\n";
        std::cout << "Выберите пункт (1-4): ";

        char ch; std::cin >> ch;
        if (ch == '1') {
            return;
        }
        else if (ch == '2') {
            std::cout << "\n--- ПРАВИЛА ---\n";
            std::cout << "Цель: набрать больше очков, чем дилер, не превышая 21.\n";
            std::cout << "Клики: H - взять карту, S - остановиться.\n";
            std::cout << "(Нажмите любую клавишу и Enter чтобы вернуться в меню)\n";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cin.get();
        }
        else if (ch == '3') {
            showAllAchievements(stats);
            std::cout << "\n(Нажмите любую клавишу и Enter чтобы вернуться в меню)\n";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cin.get();
        }
        else if (ch == '4') {
            std::cout << "\nВыход...\n";
            std::exit(0);
        }
        else {
            std::cout << "Неверный выбор. Попробуйте ещё.\n";
        }
    }
}

// ---------------- main ----------------

int main() {
    setupConsole();

    // Загружаем статистику
    PlayerStats stats = loadStats();

    allMenu(stats);
    std::srand((unsigned)std::time(0));

    bool playAgain = true;
    while (playAgain) {
        printBlackjack();

        std::vector<Card> deck = createDeck();
        shuffleDeck(deck);

        std::vector<Card> playerHand, dealerHand;

        // Флаги для отслеживания достижений
        bool isFirstDeal = true;
        bool playerGotBlackjack = false;

        std::cout << "\n--- РАЗДАЧА ---" << std::endl;

        std::cout << "\n--- РАЗДАЧА ---" << std::endl;
        // начальная раздача: игрок, дилер(скрытая), игрок, дилер(открытая)
        std::cout << "\n→ Карта игроку:" << std::endl;
        drawCardWithAnimation(deck, playerHand, DRAW_SOUND);     // первая карта игрока
        std::cout << "\n→ Карта дилеру (скрыта):" << std::endl;
        drawBackCardWithAnimation(deck, dealerHand, DRAW_SOUND); // первая карта дилера (скрыта)
        std::cout << "\n→ Карта игроку:" << std::endl;
        drawCardWithAnimation(deck, playerHand, DRAW_SOUND);     // вторая карта игрока
        std::cout << "\n→ Карта дилеру:" << std::endl;
        drawCardWithAnimation(deck, dealerHand, DRAW_SOUND);     // вторая карта дилера (открыта)

        showHandWithCards(dealerHand, "ДИЛЕР", true); // показываем с одной скрытой
        showHandWithCards(playerHand, "ВЫ");
        std::cout << "\nВаши очки: " << calculateScore(playerHand) << std::endl;

        bool playerBusted = false;
        while (true) {
            int playerScore = calculateScore(playerHand);
            if (playerScore == 21) {
                std::cout << "\n🎉 BLACKJACK! У вас 21!" << std::endl;
                playerGotBlackjack = true;  // ДОБАВИТЬ ЭТУ СТРОКУ
                playSound(SOUND_WIN_BLACK_JACK);
                break;
            }
            if (playerScore > 21) {
                std::cout << "\n💥 ПЕРЕБОР! У вас " << playerScore << std::endl; playerBusted = true; break;
                playSound(SOUND_LOSE);
            }

            std::cout << "\n┌─────────────────────────────┐" << std::endl;
            std::cout << "│ [H] Взять карту (Hit)       │" << std::endl;
            std::cout << "│ [S] Остановиться (Stand)    │" << std::endl;
            std::cout << "└─────────────────────────────┘" << std::endl;
            std::cout << "Ваш выбор: ";
            char choice; std::cin >> choice;
            if (choice == 'h' || choice == 'H') {
                Card newCard = drawCardWithAnimation(deck, playerHand, DRAW_SOUND);
                isFirstDeal = false;  // ДОБАВИТЬ ЭТУ СТРОКУ
                std::cout << "\nВы взяли карту:" << std::endl;
                drawSingleCard(newCard);
                showHandWithCards(playerHand, "ВЫ");
                std::cout << "\nВаши очки: " << calculateScore(playerHand) << std::endl;
            }
            else break;
        }

        // Переменные для отслеживания результата
        bool playerWon = false;

        if (!playerBusted) {
            std::cout << "\n--- ХОД ДИЛЕРА ---" << std::endl;
            showHandWithCards(dealerHand, "ДИЛЕР");
            std::cout << "\nОчки дилера: " << calculateScore(dealerHand) << std::endl;
            while (calculateScore(dealerHand) < 17) {
                std::cout << "\nДилер берет карту..." << std::endl;
                Card newCard = drawCardWithAnimation(deck, dealerHand, DRAW_SOUND);
                showHandWithCards(dealerHand, "ДИЛЕР");
                std::cout << "\nОчки дилера: " << calculateScore(dealerHand) << std::endl;
            }
            int ps = calculateScore(playerHand), ds = calculateScore(dealerHand);
            std::cout << "\n========================================" << std::endl;
            std::cout << "             РЕЗУЛЬТАТ" << std::endl;
            std::cout << "========================================" << std::endl;
            std::cout << "Ваши очки:     " << ps << std::endl;
            std::cout << "Очки дилера:   " << ds << std::endl;
            std::cout << "----------------------------------------" << std::endl;

            if (ds > 21) {
                std::cout << "💥 Дилер перебрал! ВЫ ВЫИГРАЛИ! 🎉" << std::endl;
                playerWon = true;
                if (ps == 21) {
                    playSound(SOUND_WIN_BLACK_JACK);
                }
                else {
                    playSound(SOUND_WIN);
                }
            }
            else if (ps > ds) {
                std::cout << "🎉 ВЫ ВЫИГРАЛИ!" << std::endl;
                playerWon = true;
                if (ps == 21) {
                    playSound(SOUND_WIN_BLACK_JACK);
                }
                else {
                    playSound(SOUND_WIN);
                }
            }
            else if (ps < ds) {
                std::cout << "😞 Дилер выиграл." << std::endl;
                playSound(SOUND_LOSE);
            }
            else {
                std::cout << "🤝 НИЧЬЯ!" << std::endl;
            }

        }
        else {
            std::cout << "\n========================================" << std::endl;
            std::cout << "😞 Вы проиграли из-за перебора." << std::endl;
            std::cout << "========================================" << std::endl;
            playSound(SOUND_LOSE);
        }

        // ДОБАВИТЬ ВЕСЬ ЭТОТ БЛОК - Обновление статистики и проверка достижений
        stats.totalGames++;

        if (playerWon) {
            stats.totalWins++;
            stats.currentWinStreak++;

            if (stats.currentWinStreak > stats.maxWinStreak) {
                stats.maxWinStreak = stats.currentWinStreak;
            }

            if (playerGotBlackjack) {
                stats.blackjackWins++;
                stats.consecutiveBlackjacks++;
            }
            else {
                stats.consecutiveBlackjacks = 0;
            }

            // Проверяем достижения
            checkAchievements(stats, true, playerGotBlackjack, isFirstDeal);
        }
        else {
            stats.currentWinStreak = 0;
            stats.consecutiveBlackjacks = 0;
        }

        // Сохраняем статистику после каждой игры
        saveStats(stats);
        // КОНЕЦ ДОБАВЛЯЕМОГО БЛОКА

        std::cout << "\n┌─────────────────────────────┐" << std::endl;
        std::cout << "│ Что дальше?                 │" << std::endl;
        std::cout << "│ [Y] Играть еще              │" << std::endl;
        std::cout << "│ [M] Вернуться в меню        │" << std::endl;
        std::cout << "└─────────────────────────────┘" << std::endl;
        std::string again;

        std::cout << "Ваш выбор: ";
        std::cin >> again;

        if (again.empty()) {
            playAgain = false;
        }
        else if (again[0] == 'y' || again[0] == 'Y') {
            playAgain = true;
        }
        else if (again[0] == 'm' || again[0] == 'M') {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            allMenu(stats);  // ИЗМЕНИТЬ: добавить параметр stats
            playAgain = true;
        }
        else {
            playAgain = false;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cout << "\n========================================" << std::endl;
    std::cout << "     Спасибо за игру! 👋" << std::endl;
    std::cout << "========================================" << std::endl;
    return 0;
}