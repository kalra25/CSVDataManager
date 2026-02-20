#ifndef WINDOW_H
#define WINDOW_H
#include <QWidget>
#include <QLabel>
#include <QTableWidget>

class QPushButton;
class Window:public QWidget
{   Q_OBJECT
    public:
      explicit Window(QWidget *parent=0);
    signals:
     ///void counterreached();
    private slots:
     void slotbuttonclicked();
    private:
     QPushButton *m_button1;
     QPushButton *m_button2;
     int m_counter;
};
class secondwindow: public QWidget
{
  Q_OBJECT
  public:
    explicit secondwindow(QWidget *parent=0);
  signals:
        
  private slots:
   void openfilepicker();
   void readCSV(const QString& filePath);
   void populate_table(const QStringList &csvlines);
   void showcontextmenu(const QPoint &pos);
   void saveTableToDatabase();
   void createDatabaseTable();
   void connecttoDatabase();
   void onItemChanged(QTableWidgetItem *item);
  private:
  QLabel* filePathLabel;
  QTableWidget *tableWidget;
};
#endif //WINDOW_H
