#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <cmath>
#include <algorithm>
#include <iomanip>

using namespace std;


// Класс музыкального трека со степенью принадлежности к стилям
class Track {
private:
    int id;
    string title;
    // Степень принадлежности к каждому стилю (индекс соответствует списку жанров)
    vector<double> genreWeights;
    /*
        "Rock",       // 0
        "Electronic", // 1
        "Pop",        // 2
        "Neoclassical", // 3
        "Rap"         // 4
    */

public:
    Track(int id, const string& title, const vector<double>& genreWeights)
        : id(id), title(title), genreWeights(genreWeights) {}

    int getId() const { return id; }
    const string& getTitle() const { return title; }
    const vector<double>& getGenreWeights() const { return genreWeights; }
    double getGenreWeight(size_t genreIndex) const {
        return genreWeights[genreIndex];
    }
};

// Класс пользователя с вкусами по стилям и оценками треков
class User {
private:
    int id;
    string name;
    // Предпочтения по стилям (например, от 0.0 до 5.0)
    vector<double> genreTastes;
    // Оценки треков: [trackId] -> оценка (0 = не слушал, 1..5 = оценка)
    map<int, double> trackRatings;

public:
    User(int id, const string& name, const vector<double>& genreTastes)
        : id(id), name(name), genreTastes(genreTastes) {}

    int getId() const { return id; }
    const string& getName() const { return name; }
    const vector<double>& getGenreTastes() const { return genreTastes; }

    void setRating(int trackId, double rating) {
        trackRatings[trackId] = rating;
    }

    bool hasListened(int trackId) const {
        auto it = trackRatings.find(trackId);
        return it != trackRatings.end() && it->second > 0.0;
    }

    double getRating(int trackId) const {
        auto it = trackRatings.find(trackId);
        return (it != trackRatings.end()) ? it->second : 0.0;
    }

    // Совместимость трека с вкусами пользователя (0..5)
    double contentScoreFor(const Track& track) const {
        const auto& weights = track.getGenreWeights();
        size_t n = min(genreTastes.size(), weights.size());
        if (n == 0) return 0.0;

        double weightedTaste = 0.0;
        double weightSum = 0.0;
        for (size_t i = 0; i < n; ++i) {
            weightedTaste += genreTastes[i] * weights[i];
            weightSum += weights[i];
        }
        return (weightSum > 0.0) ? (weightedTaste / weightSum) : 0.0;
    }
};

struct Recommendation {
    string trackName;
    double predictedScore;
    double collaborativeScore;
    double styleMatchScore;
};

// Вычисление косинусного сходства между двумя векторами равной длины
double cosineSimilarity(const vector<double>& a, const vector<double>& b) {
    if (a.size() != b.size() || a.empty()) return 0.0;

    double dotProduct = 0.0;
    double normA = 0.0;
    double normB = 0.0;

    for (size_t i = 0; i < a.size(); ++i) {
        dotProduct += a[i] * b[i];
        normA += a[i] * a[i];
        normB += b[i] * b[i];
    }

    if (normA == 0.0 || normB == 0.0) return 0.0;
    return dotProduct / (sqrt(normA) * sqrt(normB));
}

int main() {

    // База треков: у каждого заданы веса стилей (например, смешанные треки)
    vector<Track> tracks = {
        Track(0, "Linkin Park - Numb",            {0.80, 0.20, 0.00, 0.00, 0.00}),
        Track(1, "Nirvana - Smells Like Teen Spirit", {0.95, 0.00, 0.05, 0.00, 0.00}),
        Track(2, "Metallica - Master of Puppets", {1.00, 0.00, 0.00, 0.00, 0.00}),
        Track(3, "Daft Punk - Get Lucky",         {0.10, 0.50, 0.40, 0.00, 0.00}),
        Track(4, "The Weeknd - Blinding Lights",  {0.00, 0.45, 0.55, 0.00, 0.00}),
        Track(5, "Kavinsky - Nightcall",          {0.00, 0.85, 0.15, 0.00, 0.00}),
        Track(6, "Hans Zimmer - Time",            {0.00, 0.25, 0.00, 0.75, 0.00}),
        Track(7, "Ludovico Einaudi - Experience", {0.00, 0.00, 0.00, 1.00, 0.00}),
        // Смешанные треки (например, поп + рэп и рок + рэп)
        Track(8, "Post Malone - Circles",         {0.15, 0.10, 0.50, 0.00, 0.25}),
        Track(9, "Gorillaz - Feel Good Inc.",     {0.35, 0.20, 0.10, 0.00, 0.35})
    };

    // Пользователи и их вкусы по стилям [Rock, Electronic, Pop, Neoclassical, Rap]
    vector<User> users = {
        User(0, "You",           {4.8, 1.5, 1.0, 1.5, 2.0}),
        User(1, "Artem rock",    {5.0, 1.0, 0.5, 2.0, 1.0}),
        User(2, "Katya synth",   {1.0, 4.8, 4.5, 0.5, 2.0}),
        User(3, "Maks classic",  {1.0, 1.5, 0.5, 5.0, 0.0}),
        User(4, "Olya all",      {4.0, 3.5, 3.5, 2.5, 3.0})
    };

    // Оценки треков пользователями (i - id песни, 0 = не слушал)
    vector<vector<double>> rawRatings = {
        {5, 4, 0, 0, 0, 1, 0, 0, 0, 0}, // You
        {5, 5, 5, 1, 0, 0, 2, 0, 2, 4}, // Artem
        {1, 0, 0, 5, 5, 5, 0, 1, 4, 2}, // Katya
        {0, 1, 0, 2, 0, 0, 5, 5, 0, 1}, // Maks
        {4, 5, 4, 4, 0, 2, 3, 0, 3, 4}  // Olya
    };

    for (size_t u = 0; u < users.size(); ++u) {
        for (size_t t = 0; t < tracks.size(); ++t) {
            users[u].setRating(tracks[t].getId(), rawRatings[u][t]);
        }
    }

    size_t targetIdx = 0;
    const User& targetUser = users[targetIdx];

    // 1. Считаем сходство пользователей по вкусам к стилям
    vector<double> similarities(users.size(), 0.0);
    cout << "=== Have in common ===\n";
    for (size_t u = 0; u < users.size(); ++u) {
        if (u == targetIdx) continue;
        similarities[u] = cosineSimilarity(targetUser.getGenreTastes(), users[u].getGenreTastes());
        cout << users[u].getName() << ": " << fixed << setprecision(3) << similarities[u] << "\n";
    }

    // 2. Формируем рекомендации для непрослушанных треков
    vector<Recommendation> recs;
    for (const auto& track : tracks) {
        if (targetUser.hasListened(track.getId())) continue;

        double weightedSum = 0.0;
        double simSum = 0.0;

        for (size_t u = 0; u < users.size(); ++u) {
            if (u == targetIdx) continue;
            if (users[u].hasListened(track.getId()) && similarities[u] > 0.0) {
                weightedSum += similarities[u] * users[u].getRating(track.getId());
                simSum += similarities[u];
            }
        }

        double collabScore = (simSum > 0.0) ? (weightedSum / simSum) : 0.0;
        double styleScore = targetUser.contentScoreFor(track);

        // Комбинируем коллаборативную оценку и совпадение со стилями пользователя
        double finalScore = (simSum > 0.0)
            ? (0.65 * collabScore + 0.35 * styleScore)
            : styleScore;

        recs.push_back({track.getTitle(), finalScore, collabScore, styleScore});
    }

    sort(recs.begin(), recs.end(), [](const Recommendation& a, const Recommendation& b) {
        return a.predictedScore > b.predictedScore;
    });

    cout << "\n=== Personal playlist ===\n";
    for (size_t i = 0; i < recs.size(); ++i) {
        cout << i + 1 << ". " << recs[i].trackName
             << " | prediction: " << fixed << setprecision(2) << recs[i].predictedScore
             << " (users: " << recs[i].collaborativeScore
             << ", styles: " << recs[i].styleMatchScore << ")\n";
    }

    return 0;
}