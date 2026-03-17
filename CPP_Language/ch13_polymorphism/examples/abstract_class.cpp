/**
 * Chapter 13 - 예제 2: 추상 클래스
 *
 * 미디어 플레이어를 추상 클래스로 설계한다.
 * - 순수 가상 함수 (= 0)
 * - 추상 클래스 (인터페이스 역할)
 * - 구체 클래스에서 반드시 구현
 * - 다형성을 통한 통합 플레이리스트 관리
 *
 * 컴파일: g++ -std=c++17 -o abstract_class abstract_class.cpp
 */

#include <iostream>
#include <string>
#include <vector>
#include <memory>
using namespace std;

// ============================================================
// 추상 클래스: Media (미디어)
// ============================================================
class Media {
protected:
    string title;      // 제목
    string artist;     // 아티스트/제작자
    int durationSec;   // 재생 시간 (초)

public:
    Media(string title, string artist, int duration)
        : title(title), artist(artist), durationSec(duration) {
    }

    // 가상 소멸자 (상속될 클래스이므로 필수)
    virtual ~Media() = default;

    // ====================================================
    // 순수 가상 함수 (= 0): 자식이 반드시 구현해야 함
    // ====================================================
    virtual void play() const = 0;       // 재생
    virtual void stop() const = 0;       // 정지
    virtual string getType() const = 0;  // 미디어 타입 반환

    // ====================================================
    // 일반 가상 함수: 기본 구현이 있지만 재정의 가능
    // ====================================================
    virtual void displayInfo() const {
        cout << "  ┌──────────────────────────────┐" << endl;
        cout << "  │ 타입:   " << getType() << endl;
        cout << "  │ 제목:   " << title << endl;
        cout << "  │ 아티스트: " << artist << endl;
        cout << "  │ 재생시간: " << formatDuration() << endl;
        cout << "  └──────────────────────────────┘" << endl;
    }

    // ====================================================
    // 비가상 함수: 모든 미디어 공통
    // ====================================================
    string getTitle() const { return title; }
    int getDuration() const { return durationSec; }

    string formatDuration() const {
        int min = durationSec / 60;
        int sec = durationSec % 60;
        return to_string(min) + ":" + (sec < 10 ? "0" : "") + to_string(sec);
    }
};

// ============================================================
// 구체 클래스: Music (음악)
// ============================================================
class Music : public Media {
private:
    string album;    // 앨범명
    string genre;    // 장르

public:
    Music(string title, string artist, int duration,
          string album, string genre)
        : Media(title, artist, duration), album(album), genre(genre) {
    }

    // 순수 가상 함수 구현
    void play() const override {
        cout << "  ♪ 음악 재생: " << title << " - " << artist << endl;
        cout << "    ♪♪♪ ~~ 음악이 흘러나옵니다 ~~ ♪♪♪" << endl;
    }

    void stop() const override {
        cout << "  ■ 음악 정지: " << title << endl;
    }

    string getType() const override {
        return "음악 [" + genre + "]";
    }

    // displayInfo 확장
    void displayInfo() const override {
        Media::displayInfo();  // 부모의 기본 정보 출력
        cout << "  │ 앨범:   " << album << endl;
        cout << "  │ 장르:   " << genre << endl;
    }
};

// ============================================================
// 구체 클래스: Video (동영상)
// ============================================================
class Video : public Media {
private:
    string resolution;  // 해상도
    bool hasSubtitle;   // 자막 여부

public:
    Video(string title, string artist, int duration,
          string resolution = "1080p", bool subtitle = false)
        : Media(title, artist, duration),
          resolution(resolution), hasSubtitle(subtitle) {
    }

    void play() const override {
        cout << "  ▶ 동영상 재생: " << title << " [" << resolution << "]" << endl;
        if (hasSubtitle) {
            cout << "    (자막 표시 중)" << endl;
        }
        cout << "    ┌────────────────────┐" << endl;
        cout << "    │   ▶ 재생 중...     │" << endl;
        cout << "    └────────────────────┘" << endl;
    }

    void stop() const override {
        cout << "  ■ 동영상 정지: " << title << endl;
    }

    string getType() const override {
        return "동영상 [" + resolution + "]";
    }

    void displayInfo() const override {
        Media::displayInfo();
        cout << "  │ 해상도: " << resolution << endl;
        cout << "  │ 자막:   " << (hasSubtitle ? "있음" : "없음") << endl;
    }
};

// ============================================================
// 구체 클래스: Podcast (팟캐스트)
// ============================================================
class Podcast : public Media {
private:
    int episode;     // 에피소드 번호
    string topic;    // 주제

public:
    Podcast(string title, string host, int duration,
            int episode, string topic)
        : Media(title, host, duration), episode(episode), topic(topic) {
    }

    void play() const override {
        cout << "  🎙 팟캐스트 재생: " << title << " EP." << episode << endl;
        cout << "    주제: " << topic << endl;
        cout << "    진행자 " << artist << "의 이야기가 시작됩니다..." << endl;
    }

    void stop() const override {
        cout << "  ■ 팟캐스트 정지: " << title << " EP." << episode << endl;
    }

    string getType() const override {
        return "팟캐스트 EP." + to_string(episode);
    }
};

// ============================================================
// Playlist 클래스: 다형성을 활용한 플레이리스트
// ============================================================
class Playlist {
private:
    string name;
    vector<shared_ptr<Media>> items;   // 다양한 미디어를 담는 컬렉션

public:
    Playlist(string name) : name(name) {}

    // 미디어 추가 (어떤 종류든 가능!)
    void add(shared_ptr<Media> media) {
        items.push_back(media);
        cout << "  + [" << name << "]에 \"" << media->getTitle()
             << "\" 추가됨" << endl;
    }

    // 전체 재생
    void playAll() const {
        cout << "\n  ==============================" << endl;
        cout << "  플레이리스트: " << name << " (" << items.size() << "곡)" << endl;
        cout << "  총 재생시간: " << getTotalDuration() << endl;
        cout << "  ==============================\n" << endl;

        for (size_t i = 0; i < items.size(); i++) {
            cout << "  --- [" << (i + 1) << "/" << items.size() << "] ---" << endl;
            items[i]->play();    // 다형성! 각 미디어의 play()가 호출됨
            cout << endl;
        }
    }

    // 전체 정보 표시
    void showAll() const {
        cout << "\n  [플레이리스트: " << name << "]" << endl;
        for (size_t i = 0; i < items.size(); i++) {
            cout << "\n  #" << (i + 1) << endl;
            items[i]->displayInfo();  // 다형성!
        }
    }

    // 총 재생 시간
    string getTotalDuration() const {
        int total = 0;
        for (const auto& item : items) {
            total += item->getDuration();
        }
        int min = total / 60;
        int sec = total % 60;
        return to_string(min) + ":" + (sec < 10 ? "0" : "") + to_string(sec);
    }
};

// ============================================================
// 메인 함수
// ============================================================
int main() {
    cout << "========================================" << endl;
    cout << "    추상 클래스 & 다형성 데모" << endl;
    cout << "    (미디어 플레이어)" << endl;
    cout << "========================================\n" << endl;

    // --- 1. 추상 클래스는 객체를 만들 수 없음 ---
    cout << "--- [1] 추상 클래스 확인 ---" << endl;
    cout << "  Media m; // 컴파일 오류! 순수 가상 함수가 있으므로" << endl;
    cout << "  Media* ptr; // OK! 포인터는 가능" << endl;
    cout << endl;

    // --- 2. 다양한 미디어 생성 ---
    cout << "--- [2] 미디어 생성 ---" << endl;
    auto song1 = make_shared<Music>(
        "봄날", "BTS", 274, "You Never Walk Alone", "K-POP");
    auto song2 = make_shared<Music>(
        "Dynamite", "BTS", 199, "Dynamite", "팝");
    auto video1 = make_shared<Video>(
        "C++ 강의 #1", "김교수", 1800, "1080p", true);
    auto video2 = make_shared<Video>(
        "고양이 영상", "유튜버A", 180, "4K", false);
    auto podcast1 = make_shared<Podcast>(
        "개발자 토크", "이진행", 2700, 42, "C++ 다형성");

    // --- 3. 개별 재생 (다형성) ---
    cout << "--- [3] 개별 재생 ---" << endl;

    // 부모 포인터로 자식 객체를 가리킴
    Media* ptr = song1.get();
    ptr->play();    // Music::play() 호출 (동적 바인딩)
    cout << endl;

    ptr = video1.get();
    ptr->play();    // Video::play() 호출 (동적 바인딩)
    cout << endl;

    // --- 4. 플레이리스트 ---
    cout << "--- [4] 플레이리스트 생성 ---" << endl;
    Playlist playlist("내 즐겨찾기");
    playlist.add(song1);
    playlist.add(video1);
    playlist.add(podcast1);
    playlist.add(song2);
    playlist.add(video2);

    // 정보 표시
    playlist.showAll();

    // 전체 재생
    cout << "\n--- [5] 전체 재생 ---" << endl;
    playlist.playAll();

    cout << "--- 프로그램 종료 ---" << endl;
    return 0;
}
