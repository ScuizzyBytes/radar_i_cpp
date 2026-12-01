    #include <iostream>
    #include <chrono>
    #include <thread>
    #include <vector>
    #include <cstdlib>
    #include <random>
    #include <string>
    #include <algorithm>


    using namespace std;
    using namespace chrono;
    using namespace this_thread;

    void clear() {
        system("clear");
    }

    int main() {
        srand(time(NULL));

        random_device rd;
        mt19937 gen(rd());

        const size_t width = 70;
        const size_t height = 6;
        const char random_char[] = {'@', '#', '$', '%', '&', '*', '+', '-', '=', '?', '!', '^', '~'};
        const string pol(width, '-');

        vector<char> radar(width * height, '.');
        uniform_int_distribution<size_t> dist(0, radar.size() - 1);
        uniform_int_distribution<size_t> rnd_char(0, sizeof(random_char) / sizeof(random_char[0]) - 1);

        int safe_idx = 0;
        int count = 0;

        while (true) {

            safe_idx = dist(gen);
            size_t random_char_idx = rnd_char(gen);
            radar[safe_idx] = random_char[random_char_idx];

            for (size_t y = 0; y < height; ++y) {
                for (size_t x = 0; x < width; ++x) {
                    cout <<  radar[y * width + x];
                }
                cout << endl;
            }

            ++count;
            cout << "Count: " << count << ", Random Character: " << random_char[random_char_idx] << endl;
            cout << pol << endl;

            sleep_for(milliseconds(750));
            clear();
        }

        return 1;

    }