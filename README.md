# CSV DataManager

**CSV DataManager** is a lightweight desktop CSV manager built with **C++** and **Qt Widgets**, featuring **interactive tables** and **SQLite database support**.

---

### Key Features
- Load & parse CSV files
- Edit cell values directly in the table
- Copy & paste cell values
- Row highlighting and color customization
- Save & retrieve data using **SQLite**

---

### Tech Stack
**C++ | Qt Widgets | SQLite (QSqlDatabase)**

---

### Quick Start

```bash
git clone https://github.com/kalra25/CSVDataManager.git
cd CSVDataManager
qmake CSVDataManager.pro
make          # or mingw32-make on Windows
./CSVDataManager.app   # macOS
./CSVDataManager       # Linux
CSVDataManager.exe     # Windows

