#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace sf;
using namespace std;

int main() {
    srand((unsigned)time(0));
    RenderWindow win(VideoMode(800, 700), "Space Invaders");
    win.setFramerateLimit(60);

    Font font;
    if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) return 1;

    Text txt("", font, 24);
    txt.setFillColor(Color::White);

    RectangleShape line(Vector2f(2, 700));
    line.setFillColor(Color(100, 100, 100));
    line.setPosition(600, 0);

    RectangleShape btn(Vector2f(170, 50));
    btn.setFillColor(Color(0, 120, 200));
    btn.setPosition(615, 620);
    Text btnTxt("Restart", font, 22);
    btnTxt.setPosition(660, 630);

    RectangleShape player(Vector2f(50, 20));
    player.setFillColor(Color::Green);

    vector<RectangleShape> aliens;
    vector<RectangleShape> bullets;
    vector<RectangleShape> enemyBullets;
    float dir;
    int score;
    int lives;
    bool over;
    wstring msg;
    Clock shootTimer;

    auto reset = [&]() {
        aliens.clear();
        bullets.clear();
        enemyBullets.clear();
        for (int r = 0; r < 5; r++)
            for (int c = 0; c < 10; c++) {
                RectangleShape a(Vector2f(30, 20));
                a.setFillColor(Color::Red);
                a.setPosition(50.f + c * 45, 50.f + r * 40);
                aliens.push_back(a);
            }
        player.setPosition(275, 650);
        dir = 1;
        score = 0;
        lives = 3;
        over = false;
        msg = L"";
        };
    reset();

    auto show = [&](wstring s, float y) {
        txt.setString(s);
        txt.setPosition(620, y);
        win.draw(txt);
        };

    while (win.isOpen()) {
        Event e;
        while (win.pollEvent(e)) {
            if (e.type == Event::Closed) win.close();
            if (e.type == Event::KeyPressed && e.key.code == Keyboard::R) reset();
            if (e.type == Event::MouseButtonPressed &&
                btn.getGlobalBounds().contains((float)e.mouseButton.x, (float)e.mouseButton.y))
                reset();
        }

        if (!over) {
            if (Keyboard::isKeyPressed(Keyboard::Left) && player.getPosition().x > 0)
                player.move(-5, 0);
            if (Keyboard::isKeyPressed(Keyboard::Right) && player.getPosition().x < 550)
                player.move(5, 0);

            if (Keyboard::isKeyPressed(Keyboard::Space) && shootTimer.getElapsedTime().asSeconds() > 0.4) {
                RectangleShape b(Vector2f(4, 12));
                b.setFillColor(Color::White);
                b.setPosition(player.getPosition().x + 23, player.getPosition().y);
                bullets.push_back(b);
                shootTimer.restart();
            }

            float speed = 0.5f + (50 - (int)aliens.size()) * 0.05f;
            bool edge = false;
            for (auto& a : aliens) {
                a.move(dir * speed, 0);
                if (a.getPosition().x < 0 || a.getPosition().x > 570) edge = true;
                if (a.getPosition().y > 630) { over = true; msg = L"ПОРАЖЕНИЕ"; }
            }
            if (edge) {
                dir = -dir;
                for (auto& a : aliens) a.move(0, 15);
            }

            if (rand() % 60 == 0 && !aliens.empty()) {
                Vector2f p = aliens[rand() % aliens.size()].getPosition();
                RectangleShape b(Vector2f(4, 12));
                b.setFillColor(Color::Yellow);
                b.setPosition(p.x + 13, p.y + 20);
                enemyBullets.push_back(b);
            }

            for (auto& b : bullets) b.move(0, -8);
            for (auto& b : enemyBullets) b.move(0, 5);

            for (size_t i = 0; i < bullets.size();) {
                bool hit = false;
                for (size_t j = 0; j < aliens.size(); j++)
                    if (bullets[i].getGlobalBounds().intersects(aliens[j].getGlobalBounds())) {
                        aliens.erase(aliens.begin() + j);
                        score++;
                        hit = true;
                        break;
                    }
                if (hit || bullets[i].getPosition().y < 0)
                    bullets.erase(bullets.begin() + i);
                else i++;
            }

            for (size_t i = 0; i < enemyBullets.size();) {
                bool hit = enemyBullets[i].getGlobalBounds().intersects(player.getGlobalBounds());
                if (hit) lives--;
                if (hit || enemyBullets[i].getPosition().y > 700)
                    enemyBullets.erase(enemyBullets.begin() + i);
                else i++;
            }

            if (lives <= 0) { over = true; msg = L"ПОРАЖЕНИЕ"; }
            if (aliens.empty()) { over = true; msg = L"ПОБЕДА"; }
        }

        win.clear(Color::Black);
        win.draw(player);
        for (auto& a : aliens) win.draw(a);
        for (auto& b : bullets) win.draw(b);
        for (auto& b : enemyBullets) win.draw(b);
        win.draw(line);
        show(L"Счёт:", 40);
        show(to_wstring(score), 75);
        show(L"Жизни: " + to_wstring(lives), 150);
        show(msg, 250);
        win.draw(btn);
        win.draw(btnTxt);
        win.display();
    }
    return 0;
}
