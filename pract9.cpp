#include <iostream>
#include <string>
using namespace std;

struct Song {
    string title;
    string artist;
    Song* next;
    Song* prev; // used in doubly lists
};

class SinglyPlaylist {
    Song* head;
public:
    SinglyPlaylist() { head = nullptr; }

    void addSong(string title, string artist) {
        Song* newSong = new Song{title, artist, nullptr, nullptr};
        if (!head) head = newSong;
        else {
            Song* temp = head;
            while (temp->next) temp = temp->next;
            temp->next = newSong;
        }
    }

    void deleteSong(string title) {
        if (!head) return;
        Song *temp = head, *prev = nullptr;
        while (temp && temp->title != title) {
            prev = temp;
            temp = temp->next;
        }
        if (!temp) return; // not found
        if (!prev) head = temp->next;
        else prev->next = temp->next;
        delete temp;
    }

    void display() {
        Song* temp = head;
        cout << "\nSingly Playlist:\n";
        while (temp) {
            cout << temp->title << " - " << temp->artist << endl;
            temp = temp->next;
        }
    }

    void searchSong(string title) {
        Song* temp = head;
        while (temp) {
            if (temp->title == title) {
                cout << title << " found!\n";
                return;
            }
            temp = temp->next;
        }
        cout << title << " not found.\n";
    }
};

class DoublyPlaylist {
    Song* head;
public:
    DoublyPlaylist() { head = nullptr; }

    void addSong(string title, string artist) {
        Song* newSong = new Song{title, artist, nullptr, nullptr};
        if (!head) head = newSong;
        else {
            Song* temp = head;
            while (temp->next) temp = temp->next;
            temp->next = newSong;
            newSong->prev = temp;
        }
    }

    void deleteSong(string title) {
        if (!head) return;
        Song* temp = head;
        while (temp && temp->title != title) temp = temp->next;
        if (!temp) return;
        if (temp->prev) temp->prev->next = temp->next;
        else head = temp->next;
        if (temp->next) temp->next->prev = temp->prev;
        delete temp;
    }

    void displayForward() {
        cout << "\nDoubly Playlist (Forward):\n";
        Song* temp = head;
        while (temp) {
            cout << temp->title << " - " << temp->artist << endl;
            temp = temp->next;
        }
    }

    void displayBackward() {
        cout << "\nDoubly Playlist (Backward):\n";
        if (!head) return;
        Song* temp = head;
        while (temp->next) temp = temp->next;
        while (temp) {
            cout << temp->title << " - " << temp->artist << endl;
            temp = temp->prev;
        }
    }
};

class CircularPlaylist {
    Song* head;
public:
    CircularPlaylist() { head = nullptr; }

    void addSong(string title, string artist) {
        Song* newSong = new Song{title, artist, nullptr, nullptr};
        if (!head) {
            head = newSong;
            head->next = head;
        } else {
            Song* temp = head;
            while (temp->next != head) temp = temp->next;
            temp->next = newSong;
            newSong->next = head;
        }
    }

    void display() {
        if (!head) return;
        Song* temp = head;
        cout << "\nCircular Playlist:\n";
        do {
            cout << temp->title << " - " << temp->artist << endl;
            temp = temp->next;
        } while (temp != head);
    }
};

class DoublyCircularPlaylist {
    Song* head;
public:
    DoublyCircularPlaylist() { head = nullptr; }

    void addSong(string title, string artist) {
        Song* newSong = new Song{title, artist, nullptr, nullptr};
        if (!head) {
            head = newSong;
            head->next = head;
            head->prev = head;
        } else {
            Song* tail = head->prev;
            tail->next = newSong;
            newSong->prev = tail;
            newSong->next = head;
            head->prev = newSong;
        }
    }

    void displayForward(int count = 10) {
        if (!head) return;
        Song* temp = head;
        cout << "\nDoubly Circular Playlist (Forward loop view):\n";
        for (int i = 0; i < count; i++) {
            cout << temp->title << " - " << temp->artist << endl;
            temp = temp->next;
        }
    }

    void displayBackward(int count = 10) {
        if (!head) return;
        Song* temp = head->prev;
        cout << "\nDoubly Circular Playlist (Backward loop view):\n";
        for (int i = 0; i < count; i++) {
            cout << temp->title << " - " << temp->artist << endl;
            temp = temp->prev;
        }
    }
};

int main() {
    SinglyPlaylist s1;
    s1.addSong("Believer", "Imagine Dragons");
    s1.addSong("Counting Stars", "OneRepublic");
    s1.display();
    s1.searchSong("Believer");
    s1.deleteSong("Believer");
    s1.display();

    DoublyPlaylist d1;
    d1.addSong("Closer", "Chainsmokers");
    d1.addSong("Night Changes", "One Direction");
    d1.displayForward();
    d1.displayBackward();

    CircularPlaylist c1;
    c1.addSong("Heat Waves", "Glass Animals");
    c1.addSong("Let Me Down Slowly", "Alec Benjamin");
    c1.display();

    DoublyCircularPlaylist dc1;
    dc1.addSong("Shape of You", "Ed Sheeran");
    dc1.addSong("Blinding Lights", "The Weeknd");
    dc1.addSong("Starboy", "The Weeknd");
    dc1.displayForward();
    dc1.displayBackward();

    return 0;
}

