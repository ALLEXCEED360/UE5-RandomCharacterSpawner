# RandomCharacterSpawner — Unreal Engine 5 Plugin

A lightweight C++ plugin for Unreal Engine 5 that spawns random ACharacter subclasses from customizable pools. Perfect for creating dynamic NPCs, enemy spawning systems, or populating levels with varied characters.

## ✨ Features

- **Weighted & Unweighted Spawning** — Choose between simple random selection or probability-based weighted spawning
- **Editor Integration** — Preview spawns directly in the editor with undo support
- **Blueprint Callable** — Full Blueprint API for runtime spawning control  
- **Flexible Configuration** — Configurable spawn counts, radius, and rotation offsets
- **Debug Support** — Built-in logging and on-screen debug messages
- **Production Ready** — Clean C++ code following UE5 conventions

## 🎯 Quick Demo

1. Copy `RandomCharacterSpawner` to your project's `Plugins/` folder
2. Enable the plugin in **Edit → Plugins**
3. Place a `RandomCharacterSpawnerActor` in your level
4. Add Character Blueprints to the **Character Classes** array
5. Press **Play** — characters spawn automatically!

## 📋 Prerequisites

- **Unreal Engine 5.2+** (tested on UE 5.5)
- **Visual Studio 2022** with C++ game development workload
- Basic familiarity with UE5 Editor and Blueprints

## 🚀 Installation

### Option A: Manual Install (Recommended)

1. Download or clone this repository
2. Copy the `RandomCharacterSpawner` folder to:
   ```
   <YourProject>/Plugins/RandomCharacterSpawner/
   ```
3. Ensure the folder structure includes:
   - `RandomCharacterSpawner.uplugin`
   - `Source/RandomCharacterSpawner/...`
4. Open your project in Unreal Editor
5. Go to **Edit → Plugins** → find **Random Character Spawner** → Enable
6. Restart the editor when prompted

### Option B: Git Submodule

```bash
cd /path/to/YourProject
git submodule add https://github.com/<your-username>/RandomCharacterSpawner.git Plugins/RandomCharacterSpawner
git submodule update --init --recursive
```

Then enable the plugin in the editor.

## 🔧 Usage

### 1. Create Character Blueprints

- **Content Browser** → **Add New** → **Blueprint Class** → **Character**
- Name it `BP_TestCharacterA`
- Add a visible **Skeletal Mesh** (e.g., Mannequin)
- **Compile & Save**
- Repeat for additional character variants

### 2. Place the Spawner

- Find `RandomCharacterSpawnerActor` in **Place Actors** or **Content Browser → C++ Classes**
- Drag into your level viewport

### 3. Configure Properties

Select the spawner and configure in the **Details Panel**:

| Property | Description |
|----------|-------------|
| **Character Classes (Unweighted)** | Array of Character Blueprints for random selection |
| **Weighted Character Pool** | Optional weighted entries with custom probabilities |
| **Spawn On Begin Play** | Auto-spawn when gameplay starts |
| **Spawn Count** | Number of characters to spawn per trigger |
| **Spawn Radius** | Random XY offset radius around spawner location |
| **Spawn Rotation Offset** | Additional rotation applied to spawned characters |

### 4. Test Your Setup

- Open **Output Log** (**Window → Developer Tools → Output Log**)
- Press **Play** to test auto-spawning
- Watch for log messages: `[Spawner] Spawned class: BP_TestCharacterA_C at (...)`

## 🎮 Advanced Usage

### Blueprint Integration

Call these functions from Blueprint graphs or Level Blueprints:

- `SpawnRandomCharacter()` — Spawn a single random character
- `SpawnRandomCharacters(Count)` — Spawn multiple characters

**Level Blueprint Example** (Spawn on Key Press):
1. Select the spawner in your level
2. **Blueprints → Open Level Blueprint**
3. Add **Input Key** node (e.g., P key)
4. Create reference to your spawner
5. Connect: **P (Pressed) → SpawnRandomCharacters(Count=1)**

### Editor Preview Spawning

- Select the spawner in the editor
- Click the blue **Preview Spawn** button in the Details Panel
- Spawns a character directly in the editor (undoable with Ctrl+Z)

### Weighted Spawning

For probability-based spawning, use the **Weighted Character Pool**:

- Add entries with **Character Class** + **Weight** values
- Higher weights = higher spawn probability
- Example: Weight 3.0 = 3x more likely than Weight 1.0

## 🔨 Building from Source

If you modify the C++ code:

1. Right-click your `.uproject` → **Generate Visual Studio project files**
2. Open `<YourProject>.sln` in Visual Studio
3. **Build → Rebuild Solution**
4. Restart UE5 Editor or recompile via **Edit → Plugins**

## 🛠️ Troubleshooting

### Linker Errors (LNK2005, LNK1169)
**Cause:** Multiple `IMPLEMENT_MODULE` definitions  
**Fix:** Ensure the macro exists only in `RandomCharacterSpawnerModule.cpp`, clean `Binaries/` and `Intermediate/` folders, rebuild

### Can't Add Blueprint to Character Classes
**Cause:** Blueprint isn't a Character subclass  
**Fix:** Create Blueprint with **Character** as parent class (not Actor or Pawn)

### Invisible Spawned Characters
**Fix:** Ensure your Character Blueprints have visible **Skeletal Mesh** components

### Transform Gizmo Not Working
**Fix:** Press `G` to toggle Game View, ensure viewport is focused, unlock actor in World Outliner

## 📁 Project Structure

```
RandomCharacterSpawner/
├── RandomCharacterSpawner.uplugin
├── Source/RandomCharacterSpawner/
│   ├── Private/
│   │   ├── RandomCharacterSpawnerActor.cpp
│   │   └── RandomCharacterSpawnerModule.cpp
│   ├── Public/
│   │   └── RandomCharacterSpawnerActor.h
│   └── RandomCharacterSpawner.Build.cs
```

## 🚀 Distribution

### Package Plugin
- **Edit → Plugins** → find **Random Character Spawner** → **Package**
- Choose output folder for distribution-ready plugin

### Manual Distribution
- Zip the plugin folder (exclude `Binaries/`, `Intermediate/`)
- Users copy to their `<Project>/Plugins/` and enable in editor

## 🎯 Future Improvements

- [ ] Component-based spawner (attachable to any actor)
- [ ] Object pooling for performance optimization  
- [ ] Network replication support
- [ ] Editor visualization of spawn radius
- [ ] DataTable support for complex spawn configurations
- [ ] Spawn timers and wave systems

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 🙏 Credits

**Author:** ALLEXCEED360  
**Built with:** Unreal Engine 5.5, Visual Studio 2022  
**Tested on:** Windows 11

---

⭐ **Star this repo** if it helped with your UE5 project!  
🐛 **Report issues** or **suggest features** via GitHub Issues  
🤝 **Contributions welcome** via Pull Requests