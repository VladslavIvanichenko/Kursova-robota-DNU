#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <algorithm>
#include <iomanip>
using namespace std;

//  Структури даних

// Факти про гру або вподобання користувача: атрибут -> значення
typedef map<string, string> FactBase;

// Одне продукційне правило: умови + рекомендація
struct Rule {
    map<string, string> conditions;
    string recommendation;
};

// Запис про гру в базі фактів
struct Game {
    string name;
    string genre;
    string platform;
    string mode;
    string difficulty;
    string duration;
    string openWorld;
    string audience;
    double rating;
    string description;
};

// Один результат рекомендації
struct RecommendationResult {
    string gameName;
    vector<string> firedConditions;
};

//  База знань: ігри
vector<Game> buildGameDatabase() {
    return {
        {"The Witcher 3: Wild Hunt", "RPG", "PC/PlayStation/Xbox",
         "Одиночний", "Середня", "Довга", "Так", "Дорослі", 9.8,
         "Відкритий світ з багатою історією та розгалуженими квестами."},
        {"Dark Souls III", "RPG", "PC/PlayStation/Xbox",
         "Одиночний", "Висока", "Довга", "Ні", "Дорослі", 9.1,
         "Складна RPG з акцентом на бойову систему та дослідження."},
        {"StarCraft II", "Strategy", "PC",
         "Мультиплеєр", "Висока", "Довга", "Ні", "Підлітки/Дорослі", 9.2,
         "Класична стратегія в реальному часі з глибоким мультиплеєром."},
        {"Civilization VI", "Strategy", "PC",
         "Обидва", "Середня", "Довга", "Ні", "Підлітки/Дорослі", 8.9,
         "Покрокова стратегія з розвитком цивілізації від давнини до майбутнього."},
        {"Among Us", "Strategy", "PC/Mobile",
         "Мультиплеєр", "Низька", "Коротка", "Ні", "Підлітки", 7.8,
         "Соціальна дедукція з пошуком зрадника серед команди."},
        {"Resident Evil Village", "Horror", "PC/PlayStation/Xbox",
         "Одиночний", "Висока", "Середня", "Ні", "Дорослі", 8.7,
         "Атмосферний хорор від першої особи з елементами екшену."},
        {"Sekiro: Shadows Die Twice", "Action", "PC/PlayStation/Xbox",
         "Одиночний", "Висока", "Середня", "Ні", "Дорослі", 9.3,
         "Стрімкий екшен у сеттингу феодальної Японії."},
        {"Hollow Knight", "Action", "PC/Switch",
         "Одиночний", "Висока", "Середня", "Ні", "Підлітки", 9.4,
         "Метроїдванія з глибоким дослідженням підземного світу комах."},
        {"Hades", "Action", "PC/Switch",
         "Одиночний", "Середня", "Середня", "Ні", "Підлітки/Дорослі", 9.6,
         "Рогалик з глибокою бойовою системою та нарративом."},
        {"Animal Crossing: New Horizons", "Simulation", "Switch",
         "Обидва", "Низька", "Довга", "Ні", "Підлітки", 9.0,
         "Розслаблена симуляція острівного життя."},
        {"Stardew Valley", "Simulation", "PC/Switch",
         "Обидва", "Низька", "Довга", "Ні", "Підлітки", 9.4,
         "Фермерська симуляція з елементами RPG та соціальними взаємодіями."},
        {"Minecraft", "Simulation", "PC/Switch/Mobile",
         "Обидва", "Низька", "Довга", "Так", "Діти", 9.5,
         "Пісочниця з необмеженими можливостями будівництва та виживання."},
        {"Portal 2", "Puzzle", "PC",
         "Обидва", "Середня", "Коротка", "Ні", "Підлітки", 9.7,
         "Головоломка від першої особи з унікальною механікою порталів."},
        {"FIFA 24", "Sport", "PC/PlayStation/Xbox",
         "Обидва", "Середня", "Середня", "Ні", "Підлітки", 7.5,
         "Симулятор футболу з режимами кар'єри та Ultimate Team."},
        {"The Legend of Zelda: Breath of the Wild", "Adventure", "Switch",
         "Одиночний", "Середня", "Довга", "Так", "Підлітки", 9.8,
         "Відкритий світ з акцентом на дослідження та фізику."},
    };
}

//  База знань: правила
vector<Rule> buildRuleBase() {
    return {
        // RPG
        {{ {"genre","RPG"}, {"openWorld","Так"}, {"duration","Довга"} },
           "The Witcher 3: Wild Hunt"},
        {{ {"genre","RPG"}, {"openWorld","Так"}, {"difficulty","Середня"} },
           "The Witcher 3: Wild Hunt"},
        {{ {"genre","RPG"}, {"difficulty","Висока"}, {"openWorld","Ні"} },
           "Dark Souls III"},
           // Strategy
           {{ {"genre","Strategy"}, {"difficulty","Висока"}, {"platform","PC"} },
              "StarCraft II"},
           {{ {"genre","Strategy"}, {"difficulty","Середня"}, {"duration","Довга"} },
              "Civilization VI"},
           {{ {"genre","Strategy"}, {"difficulty","Низька"} },
              "Among Us"},
           {{ {"genre","Strategy"}, {"duration","Коротка"} },
              "Among Us"},
              // Horror
              {{ {"genre","Horror"}, {"difficulty","Висока"} },
                 "Resident Evil Village"},
              {{ {"genre","Horror"}, {"audience","Дорослі"} },
                 "Resident Evil Village"},
                 // Action
                 {{ {"genre","Action"}, {"difficulty","Висока"}, {"platform","PC/PlayStation/Xbox"} },
                    "Sekiro: Shadows Die Twice"},
                 {{ {"genre","Action"}, {"difficulty","Висока"}, {"platform","PC/Switch"} },
                    "Hollow Knight"},
                 {{ {"genre","Action"}, {"difficulty","Висока"}, {"platform","Switch"} },
                    "Hollow Knight"},
                 {{ {"genre","Action"}, {"difficulty","Середня"} },
                    "Hades"},
                 {{ {"genre","Action"}, {"audience","Підлітки"}, {"difficulty","Висока"} },
                    "Hollow Knight"},
                    // Simulation
                    {{ {"genre","Simulation"}, {"platform","Switch"}, {"difficulty","Низька"} },
                       "Animal Crossing: New Horizons"},
                    {{ {"genre","Simulation"}, {"platform","PC"}, {"difficulty","Низька"} },
                       "Stardew Valley"},
                    {{ {"genre","Simulation"}, {"audience","Діти"} },
                       "Minecraft"},
                    {{ {"genre","Simulation"}, {"openWorld","Так"} },
                       "Minecraft"},
                    {{ {"genre","Simulation"}, {"audience","Підлітки"}, {"platform","Switch"} },
                       "Animal Crossing: New Horizons"},
                    {{ {"genre","Simulation"}, {"audience","Підлітки"}, {"platform","PC"} },
                       "Stardew Valley"},
                       // Puzzle
                       {{ {"genre","Puzzle"} },
                          "Portal 2"},
                          // Sport
                          {{ {"genre","Sport"} },
                             "FIFA 24"},
                             // Adventure
                             {{ {"genre","Adventure"}, {"openWorld","Так"} },
                                "The Legend of Zelda: Breath of the Wild"},
                             {{ {"genre","Adventure"}, {"platform","Switch"} },
                                "The Legend of Zelda: Breath of the Wild"},
    };
}

//  Перевірка однієї умови правила
bool checkCondition(string attr, string ruleVal, string userVal) {
    // Платформа: правило "PC/PlayStation/Xbox" підходить для вибору "Xbox"
    if (attr == "platform") {
        return ruleVal.find(userVal) != string::npos;
    }
    // Режим: "Обидва" з будь-якого боку — умова виконана
    if (attr == "mode") {
        return userVal == ruleVal || userVal == "Обидва" || ruleVal == "Обидва";
    }
    // Аудиторія: "Підлітки/Дорослі" сумісне з кожним окремо
    if (attr == "audience") {
        if (userVal == ruleVal) return true;
        if (userVal == "Підлітки/Дорослі" &&
            (ruleVal == "Підлітки" || ruleVal == "Дорослі")) return true;
        if (ruleVal == "Підлітки/Дорослі" &&
            (userVal == "Підлітки" || userVal == "Дорослі")) return true;
        return false;
    }
    // Складність: "Висока" покриває "Середня", "Середня" покриває "Низька"
    if (attr == "difficulty") {
        if (userVal == ruleVal) return true;
        if (userVal == "Висока" && ruleVal == "Середня") return true;
        if (userVal == "Середня" && ruleVal == "Низька") return true;
        return false;
    }
    // Всі інші атрибути — пряме порівняння
    return userVal == ruleVal;
}

//  Механізм виведення (forward chaining)
vector<RecommendationResult> forwardChaining(FactBase& userPrefs,
    vector<Rule>& rules)
{
    vector<RecommendationResult> results;
    vector<string> alreadyRecommended;

    for (int i = 0; i < (int)rules.size(); i++) {
        bool allMatch = true;
        vector<string> matchedConditions;

        // Перевіряємо кожну умову правила
        for (map<string, string>::iterator it = rules[i].conditions.begin();
            it != rules[i].conditions.end(); ++it)
        {
            string attr = it->first;
            string ruleVal = it->second;

            // Якщо атрибут відсутній у вподобаннях — правило не спрацьовує
            if (userPrefs.find(attr) == userPrefs.end()) {
                allMatch = false;
                break;
            }

            string userVal = userPrefs[attr];

            if (!checkCondition(attr, ruleVal, userVal)) {
                allMatch = false;
                break;
            }
            matchedConditions.push_back(attr + " = " + ruleVal);
        }

        // Якщо всі умови виконані — додаємо рекомендацію (без дублювань)
        if (allMatch) {
            bool alreadyAdded = false;
            for (int j = 0; j < (int)alreadyRecommended.size(); j++) {
                if (alreadyRecommended[j] == rules[i].recommendation) {
                    alreadyAdded = true;
                    break;
                }
            }
            if (!alreadyAdded) {
                RecommendationResult res;
                res.gameName = rules[i].recommendation;
                res.firedConditions = matchedConditions;
                results.push_back(res);
                alreadyRecommended.push_back(rules[i].recommendation);
            }
        }
    }
    return results;
}


//  Діалог з користувачем
void printHeader() {
    cout << "\n================================================\n";
    cout << "   ЕКСПЕРТНА СИСТЕМА РЕКОМЕНДАЦІЇ ВІДЕОІГОР    \n";
    cout << "================================================\n\n";
}

string askQuestion(string question, vector<string> options) {
    cout << question << "\n";
    for (int i = 0; i < (int)options.size(); i++)
        cout << "  " << (i + 1) << ". " << options[i] << "\n";
    cout << "Ваш вибір: ";

    int choice = 0;
    while (true) {
        cin >> choice;
        if (choice >= 1 && choice <= (int)options.size()) break;
        cout << "Введіть число від 1 до " << options.size() << ": ";
    }
    cout << "\n";
    return options[choice - 1];
}

FactBase collectUserPreferences() {
    FactBase prefs;
    cout << "Дайте відповіді на кілька питань, і система підбере гру для вас.\n\n";

    prefs["genre"] = askQuestion("1. Який жанр вам до вподоби?",
        { "RPG", "Action", "Strategy", "Simulation", "Horror", "Puzzle", "Sport", "Adventure" });
    prefs["platform"] = askQuestion("2. На якій платформі граєте?",
        { "PC", "PlayStation", "Xbox", "Switch", "Mobile" });
    prefs["mode"] = askQuestion("3. Який режим гри бажаєте?",
        { "Одиночний", "Мультиплеєр", "Обидва" });
    prefs["difficulty"] = askQuestion("4. Бажаний рівень складності?",
        { "Низька", "Середня", "Висока" });
    prefs["duration"] = askQuestion("5. Бажана тривалість гри?",
        { "Коротка", "Середня", "Довга" });
    prefs["openWorld"] = askQuestion("6. Бажаєте відкритий світ?",
        { "Так", "Ні" });
    prefs["audience"] = askQuestion("7. Для якої аудиторії?",
        { "Діти", "Підлітки", "Дорослі", "Підлітки/Дорослі" });

    return prefs;
}

//  Вивід результатів
void printResults(vector<RecommendationResult>& results, vector<Game>& gameDb) {
    cout << "================================================\n";

    if (results.empty()) {
        cout << "На жаль, за заданими параметрами ігор не знайдено.\n";
        cout << "Спробуйте змінити один або кілька параметрів.\n";
        return;
    }

    cout << "РЕКОМЕНДОВАНІ ІГРИ (" << results.size() << "):\n";
    cout << "================================================\n\n";

    for (int i = 0; i < (int)results.size(); i++) {
        cout << (i + 1) << ". " << results[i].gameName << "\n";

        for (int j = 0; j < (int)gameDb.size(); j++) {
            if (gameDb[j].name == results[i].gameName) {
                cout << "   Рейтинг: " << fixed
                    << setprecision(1) << gameDb[j].rating << "/10\n";
                cout << "   " << gameDb[j].description << "\n";
                break;
            }
        }

        cout << "   Підстава для рекомендації:\n";
        for (int k = 0; k < (int)results[i].firedConditions.size(); k++)
            cout << "     + " << results[i].firedConditions[k] << "\n";
        cout << "\n";
    }
}

//  Точка входу
int main() {
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif

    vector<Game> gameDb = buildGameDatabase();
    vector<Rule> ruleBase = buildRuleBase();

    bool again = true;
    while (again) {
        printHeader();
        FactBase userPrefs = collectUserPreferences();
        vector<RecommendationResult> results = forwardChaining(userPrefs, ruleBase);
        printResults(results, gameDb);

        cout << "Бажаєте спробувати ще раз? (1 - Так, 2 - Ні): ";
        int choice = 0;
        cin >> choice;
        again = (choice == 1);
    }

    cout << "\nДякуємо за використання системи!\n";
    return 0;
}