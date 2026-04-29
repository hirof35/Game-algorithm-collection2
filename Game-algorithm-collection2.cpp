#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

// --- 基本構造体 ---
struct Vec2 {
    double x, y;
    Vec2 operator+(const Vec2& other) const { return {x + other.x, y + other.y}; }
    Vec2& operator+=(const Vec2& other) { x += other.x; y += other.y; return *this; }
    Vec2 operator*(double s) const { return {x * s, y * s}; }
};

struct GameObject {
    Vec2 pos;
    Vec2 vel;
    bool active = true;
};

// --- メインシステム ---
int main() {
    // 1. 定数・設定
    const double dt = 0.016; // 約60FPS想定
    const double gravity = 980.0;
    const double groundY = 500.0;
    const double screenW = 800.0, screenH = 600.0;

    // 2. エンティティ管理
    GameObject player{{100, 500}, {0, 0}};
    std::vector<GameObject> bullets;
    std::vector<GameObject> particles;
    std::vector<GameObject> items = {{{300, 500}, {0, 0}}, {{500, 500}, {0, 0}}};

    bool isJumping = false;

    // --- メインループ（擬似的な100フレーム実行） ---
    for (int frame = 0; frame < 100; ++frame) {
        
        // A. 入力処理 (擬似)
        if (frame == 10) { // 10フレーム目にジャンプ
            player.vel.y = -500.0;
            isJumping = true;
        }
        if (frame % 20 == 0) { // 定期的に弾を発射
            bullets.push_back({{player.pos.x, player.pos.y}, {400, 0}});
        }

        // B. 物理更新：プレイヤー（ジャンプ）
        if (isJumping) {
            player.vel.y += gravity * dt;
            player.pos += player.vel * dt;
            if (player.pos.y >= groundY) {
                player.pos.y = groundY;
                player.vel.y = 0;
                isJumping = false;
            }
        }

        // C. 物理更新：弾（移動と画面外削除）
        for (auto& b : bullets) {
            b.pos += b.vel * dt;
            if (b.pos.x > screenW) b.active = false;
        }
        std::erase_if(bullets, [](const GameObject& b) { return !b.active; });

        // D. 当たり判定：アイテム取得
        for (auto& item : items) {
            double dx = player.pos.x - item.pos.x;
            double dy = player.pos.y - item.pos.y;
            if (std::sqrt(dx*dx + dy*dy) < 30.0) { // 距離30以内なら取得
                item.active = false;
                // 取得時にパーティクル生成
                for(int i=0; i<5; ++i) 
                    particles.push_back({item.pos, {(double)(rand()%200-100), (double)(rand()%-200)}});
            }
        }
        std::erase_if(items, [](const GameObject& i) { return !i.active; });

        // E. 物理更新：パーティクル
        for (auto& p : particles) {
            p.vel.y += gravity * 0.5 * dt; // 軽めの重力
            p.pos += p.vel * dt;
        }

        // F. デバッグ出力（プレイヤー座標のみ）
        if (frame % 10 == 0) {
            std::cout << "Frame: " << frame 
                      << " | Player Pos: (" << player.pos.x << ", " << player.pos.y << ")"
                      << " | Bullets: " << bullets.size() << std::endl;
        }
    }

    return 0;
}
