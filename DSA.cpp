
#include <iostream>
using namespace std;

class Music {
    struct Song {
        int id;
        char name[50], artist[50];
    } s[100];

    struct Playlist {
        int id, songs[100], count;
        char name[50];
    } p[50];

    int sc = 0, pc = 0;

public:
    void addSong() {
        cout << "Song ID: "; cin >> s[sc].id;
        cin.ignore(1000, '\n');
        cout << "Song Name: "; cin.getline(s[sc].name, 50);
        cout << "Artist: "; cin.getline(s[sc].artist, 50);
        sc++;
        cout << "Song added\n";
    }

    void showSongs() {
        for (int i = 0; i < sc; i++)
            cout << s[i].id << " " << s[i].name << " "
                 << s[i].artist << endl;
    }

    void searchSong() {
        int id; cout << "Song ID: "; cin >> id;
        for (int i = 0; i < sc; i++)
            if (s[i].id == id) {
                cout << s[i].name << " - " << s[i].artist << endl;
                return;
            }
        cout << "Song not found\n";
    }

    void deleteSong() {
        int id; cout << "Song ID: "; cin >> id;
        for (int i = 0; i < sc; i++)
            if (s[i].id == id) {
                for (int j = 0; j < pc; j++)
                    for (int k = 0; k < p[j].count; k++)
                        if (p[j].songs[k] == id) {
                            for (int x = k; x < p[j].count - 1; x++)
                                p[j].songs[x] = p[j].songs[x + 1];
                            p[j].count--;
                            k--;
                        }
                for (int j = i; j < sc - 1; j++) s[j] = s[j + 1];
                sc--;
                cout << "Song deleted\n";
                return;
            }
        cout << "Song not found\n";
    }

    void createPlaylist() {
        cout << "Playlist ID: "; cin >> p[pc].id;
        cin.ignore(1000, '\n');
        cout << "Playlist Name: "; cin.getline(p[pc].name, 50);
        p[pc].count = 0;
        pc++;
        cout << "Playlist created\n";
    }

    void showPlaylists() {
        for (int i = 0; i < pc; i++)
            cout << p[i].id << " " << p[i].name
                 << " Songs: " << p[i].count << endl;
    }

    void addToPlaylist() {
        int id, sid;
        cout << "Playlist ID: "; cin >> id;
        cout << "Song ID: "; cin >> sid;

        for (int i = 0; i < pc; i++)
            if (p[i].id == id) {
                for (int j = 0; j < sc; j++)
                    if (s[j].id == sid) {
                        p[i].songs[p[i].count++] = sid;
                        cout << "Song added to playlist\n";
                        return;
                    }
                cout << "Song not found\n";
                return;
            }
        cout << "Playlist not found\n";
    }

    void removeFromPlaylist() {
        int id, sid;
        cout << "Playlist ID: "; cin >> id;
        cout << "Song ID: "; cin >> sid;

        for (int i = 0; i < pc; i++)
            if (p[i].id == id)
                for (int j = 0; j < p[i].count; j++)
                    if (p[i].songs[j] == sid) {
                        for (int k = j; k < p[i].count - 1; k++)
                            p[i].songs[k] = p[i].songs[k + 1];
                        p[i].count--;
                        cout << "Song removed\n";
                        return;
                    }
        cout << "Record not found\n";
    }

    void searchPlaylist() {
        int id; cout << "Playlist ID: "; cin >> id;
        for (int i = 0; i < pc; i++)
            if (p[i].id == id) {
                cout << "Playlist: " << p[i].name << endl;
                return;
            }
        cout << "Playlist not found\n";
    }

    void playNext() {
        int id; cout << "Playlist ID: "; cin >> id;
        for (int i = 0; i < pc; i++)
            if (p[i].id == id) {
                if (p[i].count == 0) {
                    cout << "Playlist is empty\n";
                    return;
                }
                int sid = p[i].songs[0];
                for (int j = 0; j < sc; j++)
                    if (s[j].id == sid) {
                        cout << "Now Playing: " << s[j].name
                             << " by " << s[j].artist << endl;
                        return;
                    }
            }
        cout << "Playlist not found\n";
    }

    void showPlaylistSongs() {
        int id; cout << "Playlist ID: "; cin >> id;
        for (int i = 0; i < pc; i++)
            if (p[i].id == id) {
                for (int j = 0; j < p[i].count; j++)
                    for (int k = 0; k < sc; k++)
                        if (s[k].id == p[i].songs[j])
                            cout << s[k].name << " - "
                                 << s[k].artist << endl;
                return;
            }
        cout << "Playlist not found\n";
    }

    void deletePlaylist() {
        int id; cout << "Playlist ID: "; cin >> id;
        for (int i = 0; i < pc; i++)
            if (p[i].id == id) {
                for (int j = i; j < pc - 1; j++) p[j] = p[j + 1];
                pc--;
                cout << "Playlist deleted\n";
                return;
            }
        cout << "Playlist not found\n";
    }
};

int main() {
    Music m;
    int ch;

    do {
        cout << "\n--- MUSIC PLAYLIST MANAGEMENT ---\n";
        cout << "1. Add Song\n2. Display Songs\n3. Search Song\n";
        cout << "4. Delete Song\n5. Create Playlist\n6. Display Playlists\n";
        cout << "7. Add Song to Playlist\n8. Remove Song from Playlist\n";
        cout << "9. Search Playlist\n10. Play Next Song\n";
        cout << "11. Display Playlist Songs\n12. Delete Playlist\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> ch;

        switch (ch) {
            case 1: m.addSong(); break;
            case 2: m.showSongs(); break;
            case 3: m.searchSong(); break;
            case 4: m.deleteSong(); break;
            case 5: m.createPlaylist(); break;
            case 6: m.showPlaylists(); break;
            case 7: m.addToPlaylist(); break;
            case 8: m.removeFromPlaylist(); break;
            case 9: m.searchPlaylist(); break;
            case 10: m.playNext(); break;
            case 11: m.showPlaylistSongs(); break;
            case 12: m.deletePlaylist(); break;
            case 0: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice\n";
        }
    } while (ch != 0);

    return 0;
}
