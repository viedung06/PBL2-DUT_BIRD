# 🏗️ Kiến Trúc Dự Án DUT Bird

> **Tech Stack:** C++17 · SFML 3.0.2 · CMake + Ninja · GCC 15.2.0 (MSYS2/UCRT64)

---

## 1. Tổng Quan Kiến Trúc (Modular Game Architecture)

Dự án được tổ chức theo **kiến trúc hướng module (Modular Architecture)** dành cho game 2D thời gian thực, xoay quanh **Game Loop + Stack-based State Machine + Composition**, không ép theo mô hình phân tầng chặt kiểu ứng dụng CRUD:

- **Core Loop (`core/Game`):** Chạy vòng lặp `processEvents → update(dt) → render` và điều phối `StateMachine`.
- **State Machine & UI (`states/`, `ui/`):** Quản lý 5 màn hình theo ngăn xếp (`Menu`, `Play`, `Pause`, `GameOver`, `Leaderboard`) và các thành phần giao diện (`Button`, `UiHelpers`).
- **Gameplay (`entities/`, `components/`, `systems/`):** `PlayState` sở hữu và điều phối các thực thể (`Bird`, `Pipe`/`MovingPipe`, `Ground`) cùng các hệ thống (`PipeSpawnerSystem`, `PowerUpSystem`, `ScoreSystem`, `collision`).
- **Shared Services & Data Structures (`core/`, `datastructures/`):** 3 Singleton dùng chung (`AssetManager`, `GameSettings`, `DifficultyManager`) và 2 cấu trúc dữ liệu tự cài đặt (`my_queue`, `my_hash_map`).
- **Nền tảng & Tệp dữ liệu (`SFML 3.0.2`, `assets/`):** Thư viện SFML được các module đồ họa/âm thanh gọi trực tiếp; các tệp JSON và `highscores_*.txt` nằm trong `assets/`.

```mermaid
flowchart TB
    GAME["<b>Game Loop (main.cpp, Game)</b><br/>processEvents → update(dt) → render"]

    subgraph MODULES["Các khối Module chính"]
        direction LR
        STATES["<b>States & UI</b><br/>StateMachine · 5 States<br/>Button · UiHelpers"]
        GAMEPLAY["<b>Gameplay</b><br/>Entities (Bird, Pipe, Ground)<br/>Components (x5)<br/>Systems (PipeSpawn, PowerUp,<br/>Score, collision)"]
        SERVICES["<b>Shared Services & DS</b><br/>AssetManager · GameSettings<br/>DifficultyManager · GameConfig<br/>my_queue · my_hash_map"]
    end

    BASE["<b>Thư viện & Tệp dữ liệu</b><br/>SFML 3.0.2 (Window, Graphics, Audio) · assets/ (JSON, highscores_*.txt, Textures, Sounds, Fonts)"]

    GAME --> STATES
    STATES -- "PlayState điều phối" --> GAMEPLAY
    STATES -. "dùng chung" .-> SERVICES
    GAMEPLAY -. "dùng chung" .-> SERVICES
    STATES --> BASE
    GAMEPLAY --> BASE
    SERVICES --> BASE

    style GAME fill:#1565C0,stroke:#0D47A1,color:#fff
    style STATES fill:#E3F2FD,stroke:#1565C0,color:#0D47A1
    style GAMEPLAY fill:#E8F5E9,stroke:#2E7D32,color:#1B5E20
    style SERVICES fill:#F3E5F5,stroke:#6A1B9A,color:#4A148C
    style BASE fill:#ECEFF1,stroke:#37474F,color:#263238
```

### Luồng đọc/ghi dữ liệu trên ổ đĩa (`assets/`)

Các lớp làm việc trực tiếp với hệ thống tệp:

```mermaid
flowchart LR
    subgraph CODE["Lớp xử lý dữ liệu"]
        AM["AssetManager"]
        DM["DifficultyManager"]
        GS["GameSettings"]
        SS["ScoreSystem"]
    end

    subgraph DISK["Thư mục lưu trữ (assets/)"]
        MF[("data/manifest.json<br/>textures / sounds / fonts")]
        DF[("data/difficulty.json")]
        ST[("data/settings.json")]
        HS[("highscores_easy.txt<br/>highscores_normal.txt<br/>highscores_hard.txt")]
    end

    AM -- "Đọc (Read)" --> MF
    DM -- "Đọc (Read)" --> DF
    GS <-- "Đọc / Ghi (Read & Write)" --> ST
    SS <-- "Đọc / Ghi Top 10 (Read & Write)" --> HS

    style AM fill:#EDE7F6,stroke:#5E35B1,color:#311B92
    style DM fill:#EDE7F6,stroke:#5E35B1,color:#311B92
    style GS fill:#EDE7F6,stroke:#5E35B1,color:#311B92
    style SS fill:#E8F5E9,stroke:#2E7D32,color:#1B5E20
```

> [!NOTE]
> - `assets/data/skins.json` hiện có trong thư mục tài nguyên nhưng chưa được nạp trong mã nguồn (dự trữ cho mở rộng sau).
> - `assets/highscores.txt` là tệp cũ từ phiên bản trước; `ScoreSystem` hiện chỉ đọc/ghi 3 tệp `highscores_{easy|normal|hard}.txt`.
> - Về phụ thuộc giữa các thư mục: `include/entities/Pipe.h` hiện `#include "systems/PipeEffect.h"` để giữ `PipeEffectStack` bên trong `Pipe`.

---

## 2. Sơ Đồ Lớp Chi Tiết (Class Diagram)

### 2.1 Core & Services Layer

```mermaid
classDiagram
    direction LR

    class Game {
        -RenderWindow m_window
        -Clock m_clock
        -bool m_isRunning
        -StateMachine m_stateMachine
        +Game()
        +run() void
        -processEvents() void
        -update(dt) void
        -render() void
    }

    class AssetManager {
        -my_hash_map m_textures
        -my_hash_map m_fonts
        -my_hash_map m_soundBuffers
        -vector m_audioChannels
        -bool m_isMuted
        +getInstance()$ AssetManager
        +loadManifest(path) bool
        +getTexture(key) Texture
        +getFont(key) Font
        +playSound(key) void
        +toggleMute() void
        +setMuted(muted) void
    }

    class GameSettings {
        +string difficulty
        +string giftSkin
        +string backgroundTheme
        +float masterVolume
        +float sfxVolume
        +bool muted
        +getInstance()$ GameSettings
        +load(path) void
        +save(path) void
        +cycleGiftSkin() void
        +cycleBackground() void
        +toggleMuteAndSave() void
    }

    class DifficultyManager {
        -vector m_presets
        -string m_currentDifficultyId
        +getInstance()$ DifficultyManager
        +loadFromFile(path) bool
        +getCurrentPreset() DifficultyPreset
        +setDifficulty(id) void
        +cycleDifficulty() void
    }

    class DifficultyPreset {
        <<struct>>
        +string id
        +string name
        +float gapSize
        +float pipeSpeed
        +float spawnInterval
        +float rateGift
        +int scoreMultiplier
    }

    Game *-- StateMachine : sở hữu
    DifficultyManager *-- DifficultyPreset : gồm 3 mức
    GameSettings --> AssetManager : đồng bộ mute
```

### 2.2 State Machine

```mermaid
classDiagram
    direction TB

    class StateMachine {
        -vector m_states
        -PendingAction m_pendingAction
        -unique_ptr m_pendingState
        +changeState(newState) void
        +pushState(newState) void
        +popState() void
        +applyPendingChanges() void
        +handleInput(event) void
        +update(dt) void
        +render(target) void
        +isEmpty() bool
        +clear() void
    }

    class GameState {
        <<abstract>>
        +enter()* void
        +exit()* void
        +handleInput(event)* void
        +update(dt)* void
        +render(target)* void
    }

    class MenuState {
        -Button m_playButton
        -Button m_leaderboardButton
        -Button m_audioButton
    }

    class PlayState {
        -Bird m_bird
        -Ground m_ground
        -PipeSpawnerSystem m_pipeSpawner
        -PowerUpSystem m_powerUpSystem
        -ScoreSystem m_scoreSystem
        -Button m_pauseButton
    }

    class PauseState {
        -Button m_resumeButton
        -Button m_audioButton
        -Button m_leaderboardButton
        -Button m_menuButton
    }

    class GameOverState {
        -int m_score
        -int m_highScore
        -MedalType m_medalType
        -Button m_restartButton
        -Button m_menuButton
    }

    class LeaderboardState {
        -vector m_tabButtons
        -size_t m_currentTabIndex
        -Button m_backButton
    }

    StateMachine o-- GameState : ngăn xếp
    GameState <|-- MenuState
    GameState <|-- PlayState
    GameState <|-- PauseState
    GameState <|-- GameOverState
    GameState <|-- LeaderboardState
```

### 2.3 Entities & Components

```mermaid
classDiagram
    direction LR

    class Bird {
        -TransformComponent m_transform
        -ColliderComponent m_collider
        -RenderComponent m_render
        -AnimatorComponent m_animator
        -TimedEffect m_shield
        -TimedEffect m_invulnerable
        -TimedEffect m_enlarge
        -TimedEffect m_speedBoost
        -float m_velocityY
        -bool m_isDying
        -bool m_isDead
        +jump() void
        +takeHit() bool
        +updateDeath(dt) void
        +activateShield(duration) void
        +activateEnlarge(duration) void
        +activateSpeedBoost(duration) void
        +getHitbox() FloatRect
        +getModifiedSpeed(baseSpeed) float
    }

    class TransformComponent {
        <<struct>>
        +Vector2f position
        +Angle rotation
        +Vector2f scale
    }

    class ColliderComponent {
        <<struct>>
        +Vector2f offset
        +Vector2f size
        +getAABB(position, scale) FloatRect
    }

    class RenderComponent {
        -optional m_sprite
        +setTexture(texture) void
        +setOrigin(origin) void
        +draw(target, transform) void
    }

    class AnimatorComponent {
        -float m_timer
        -float m_duration
        +triggerFlap(duration) void
        +update(dt) void
        +getProceduralScaleY() float
    }

    class TimedEffect {
        <<struct>>
        +float remaining
        +start(duration) void
        +tick(dt) void
        +reset() void
        +active() bool
    }

    class Pipe {
        -float m_x
        -float m_gapY
        -float m_gapSize
        -bool m_passed
        -PipeEffectStack m_effectStack
        +update(dt, speed)* void
        +getTopHitbox() FloatRect
        +getBottomHitbox() FloatRect
        +render(target) void
    }

    class MovingPipe {
        -float m_baseGapY
        -float m_amplitude
        -float m_frequency
        +update(dt, speed) void
    }

    class Ground {
        -float m_offsetX
        -bool m_isPaused
        +update(dt, speed) void
        +getHitbox() FloatRect
        +render(target) void
    }

    Bird *-- TransformComponent
    Bird *-- ColliderComponent
    Bird *-- RenderComponent
    Bird *-- AnimatorComponent
    Bird *-- TimedEffect : x4
    Pipe <|-- MovingPipe : kế thừa
```

### 2.4 Systems

```mermaid
classDiagram
    direction LR

    class PipeSpawnerSystem {
        -my_queue m_pipesQueue
        -float m_spawnInterval
        -function m_onPipeSpawned
        +update(dt, speed) void
        +draw(target) void
        +checkPassedPipe(birdX) bool
        +setOnPipeSpawned(callback) void
        +getPipes() my_queue
    }

    class PowerUpSystem {
        -vector m_giftBoxes
        +update(dt, bird) void
        +draw(target) void
        +spawnGiftBox(x, y) void
        +collect(bird, scoreSystem) bool
        -applyEffect(type, bird, scoreSystem)$ void
    }

    class GiftBox {
        +Vector2f position
        +PowerUpType type
        +bool collected
        +update(dt, speed) void
        +draw(target, skinKey) void
        +getHitbox() FloatRect
    }

    class PowerUpType {
        <<enumeration>>
        Shield
        SpeedBoost
        Enlarge
        Coin
    }

    class ScoreSystem {
        -int m_currentScore
        -string m_difficultyId
        -vector m_topScores
        +addScore(points) void
        +submitCurrentScore() void
        +loadScores() void
        +saveScores() void
        +getTop10ForDifficulty(id)$ vector
    }

    class collision {
        <<namespace>>
        +checkCollisions(bird, pipes, ground) bool
    }

    class PipeEffectStack {
        -vector m_effects
        +addEffect(effect) void
        +update(dt, pipe) void
        +render(target, pipe) void
        +clear() void
    }

    PowerUpSystem o-- GiftBox : quản lý
    GiftBox --> PowerUpType
```

### 2.5 Data Structures & UI

```mermaid
classDiagram
    direction LR

    class my_queue~T~ {
        -Node m_head
        -Node m_tail
        -size_t m_size
        +push(value) void
        +pop() void
        +front() T
        +empty() bool
        +size() size_t
        +clear() void
        +forEach(func) void
    }

    class my_hash_map~K~ {
        -vector m_buckets
        -size_t m_size
        -Hash m_hash
        +find(key) iterator
        +emplace(key, value) pair
        +operator[](key) Value
        +clear() void
        +size() size_t
    }

    class Button {
        -RectangleShape m_shape
        -optional m_text
        -bool m_isHovered
        -function m_onClick
        +update(mousePos) void
        +handleEvent(event, mousePos) bool
        +render(target) void
        +setCallback(callback) void
    }

    class UiHelpers {
        <<namespace ui>>
        +centerOrigin(text) void
        +makeBackgroundSprite(key, height) Sprite
    }
```

---

## 3. Luồng Chuyển Trạng Thái (State Machine Flow)

```mermaid
flowchart LR
    START(("🎮 Start")) --> MENU["MenuState"]

    subgraph GAMEPLAY["Luồng chơi chính"]
        direction TB
        PLAY["PlayState"]
        PAUSE["PauseState (Overlay)"]
        PLAY -- "P / Escape (push)" --> PAUSE
        PAUSE -- "Resume / Escape (pop)" --> PLAY
    end

    MENU -- "PLAY / Space" --> PLAY
    PLAY -- "Chim chết" --> OVER["GameOverState"]

    OVER -- "PLAY AGAIN" --> PLAY
    OVER -- "MENU" --> MENU
    PAUSE -- "MENU" --> MENU

    MENU -- "LEADERBOARD" --> LB["LeaderboardState"]
    PAUSE -. "LEADERBOARD" .-> LB
    OVER -. "LEADERBOARD" .-> LB
    LB -- "BACK" --> MENU

    MENU -- "Escape" --> EXIT(("❌ Thoát"))

    style MENU fill:#4CAF50,color:#fff
    style PLAY fill:#2196F3,color:#fff
    style PAUSE fill:#FF9800,color:#fff
    style OVER fill:#f44336,color:#fff
    style LB fill:#9C27B0,color:#fff
    style EXIT fill:#333,color:#fff
```

---

## 4. Luồng Thực Thi 1 Khung Hình (Gameplay Loop)

```mermaid
sequenceDiagram
    participant G as Game
    participant SM as StateMachine
    participant PS as PlayState
    participant E as Entities (Bird/Ground)
    participant S as Systems (Pipe/PowerUp/Score)
    participant C as collision

    rect rgb(235, 245, 255)
        Note over G,E: Pha 1 - Nhận đầu vào (Input)
        G->>SM: handleInput(event)
        SM->>PS: handleInput(event)
        PS->>E: Bird::handleEvent(event)
    end

    rect rgb(235, 250, 235)
        Note over G,C: Pha 2 - Cập nhật logic & va chạm (Update)
        G->>SM: update(dt)
        SM->>PS: update(dt)
        PS->>E: Bird::update / Ground::update
        PS->>S: PipeSpawner::update (callback sinh GiftBox)
        PS->>S: PowerUpSystem::update & collect
        PS->>S: checkPassedPipe & addScore
        PS->>C: checkCollisions(bird, pipes, ground)
        C-->>PS: true khi chim chết
    end

    rect rgb(255, 245, 235)
        Note over G,S: Pha 3 - Vẽ khung hình (Render)
        G->>SM: render(target)
        SM->>PS: render(target)
        PS->>S: vẽ ống và hộp quà
        PS->>E: vẽ mặt đất và chim
    end

    G->>SM: applyPendingChanges()
```

---

## 5. Cấu Trúc Thư Mục

```
PBL2_DEMO/
├── 📁 include/                 ← Toàn bộ khai báo (.h), không viết inline trừ template
│   ├── 📁 components/          (TransformComponent, ColliderComponent, RenderComponent, AnimatorComponent, TimedEffect)
│   ├── 📁 core/                (Game, GameConfig, AssetManager, GameSettings, DifficultyConfig)
│   ├── 📁 datastructures/      (my_queue, my_hash_map — template header-only)
│   ├── 📁 entities/            (Bird, Pipe, MovingPipe, Ground)
│   ├── 📁 states/              (GameState, StateMachine, Menu, Play, Pause, GameOver, Leaderboard)
│   ├── 📁 systems/             (PipeSpawn, PowerUp, ScoreSystem, collisionmanage, PipeEffect)
│   └── 📁 ui/                  (Button, UiHelpers)
├── 📁 src/                     ← Cài đặt (.cpp) tách biệt hoàn toàn với .h
│   ├── main.cpp
│   ├── 📁 components/          (AnimatorComponent, ColliderComponent, RenderComponent, TimedEffect)
│   ├── 📁 core/                (Game, AssetManager, GameSettings, DifficultyConfig)
│   ├── 📁 entities/            (Bird, Pipe, MovingPipe, Ground)
│   ├── 📁 states/              (StateMachine, Menu, Play, Pause, GameOver, Leaderboard)
│   ├── 📁 systems/             (PipeSpawn, PowerUp, ScoreSystem, collisionmanage, PipeEffect)
│   └── 📁 ui/                  (Button, UiHelpers)
├── 📁 assets/                  ← Tầng dữ liệu & tài nguyên (Data Layer)
│   ├── 📁 data/                (manifest.json, difficulty.json, settings.json, skins.json*)
│   ├── 📁 textures/            (bird, pipe, ground, background, gift, ui)
│   ├── 📁 fonts/               (arial.ttf)
│   ├── 📁 sounds/              (click, die, flap, hit, point)
│   └── highscores_*.txt        (highscores_easy/normal/hard.txt)
├── 📁 build/                   ← CMake build output
└── CMakeLists.txt              (GLOB_RECURSE với CONFIGURE_DEPENDS)
```

---

## 6. Mẫu Thiết Kế Đã Áp Dụng

| Mẫu thiết kế | Nơi áp dụng | Mô tả |
|---|---|---|
| **State Machine** (Stack-based) | `StateMachine` + 5 States | Quản lý trạng thái game, hỗ trợ push/pop cho overlay (`PauseState`) |
| **Singleton** | `AssetManager`, `GameSettings`, `DifficultyManager` | Truy cập toàn cục, khởi tạo lười (lazy init) |
| **Composition** | `Bird` = 4 Components + 4 `TimedEffect` | Ưu tiên hợp thành thay vì kế thừa `sf::Drawable` hoặc lặp biến cờ/timer |
| **Inheritance (có chọn lọc)** | `GameState` ← 5 States; `Pipe` ← `MovingPipe` | Chỉ dùng ở 2 chỗ thực sự cần đa hình hành vi |
| **Template Method** | `GameState::enter/exit/handleInput/update/render` | Giao diện vòng đời chung cho mọi state |
| **Observer-like Callback** | `Button::setCallback`, `PipeSpawnerSystem::setOnPipeSpawned` | Tách rời việc sinh ống khỏi việc sinh hộp quà giữa các system |
| **Data-Driven** | `manifest.json`, `difficulty.json`, `settings.json` | Tách đường dẫn tài nguyên và tham số gameplay ra tệp cấu hình |
| **RAII & Rule of Five** | `my_queue`, `my_hash_map`, `PipeEffectStack`, `std::unique_ptr` | Tự động giải phóng bộ nhớ, cấm copy và hỗ trợ move an toàn |
| **Object Pool (audio)** | `AssetManager::m_audioChannels[16]` | Tái sử dụng 16 kênh âm thanh theo vòng tròn |

---

## 7. Thống Kê Code

| Thành phần | Số file (`.h` + `.cpp`) | Namespace |
|---|---|---|
| Core | 5 + 4 = **9** | `core` |
| Components | 5 + 4 = **9** | `components` |
| Entities | 4 + 4 = **8** | `entities` |
| States | 7 + 6 = **13** | `states` |
| Systems | 5 + 5 = **10** | `systems`, `systems::collision` |
| UI | 2 + 2 = **4** | `ui` |
| Data Structures | 2 + 0 = **2** | `datastructures` |
| Entry | 0 + 1 = **1** | — |
| **Tổng** | **30 + 26 = 56 file** | |
