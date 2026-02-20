#include "window.h"
#include<QPushButton>
#include<QApplication>
#include <QVBoxLayout>
#include <QLabel>
#include <QStringList>
#include <QDebug>
#include <QFileDialog>
#include <QTableWidget>
#include <QStringList>
#include <QFile>
#include <QClipboard>
#include <QMenu>
#include <QColorDialog>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>


//First class constructor
Window::Window(QWidget *parent):
QWidget(parent)
{
    setFixedSize(300,100);
    m_button1=new QPushButton("Close", this);
    m_button1->setGeometry(80,50,100,30);
    connect(m_button1, SIGNAL(clicked()),QApplication::instance(),SLOT(quit()));
    
    m_button2=new QPushButton("Browse...",this);
    m_button2->setGeometry(180,50,100,30);
    ///m_button2->setCheckable(true);
    connect(m_button2,SIGNAL(clicked(bool)),this,SLOT(slotbuttonclicked()));
    ///connect(this,SIGNAL(counterreached()),QApplication::instance(), SLOT(quit()));
}

//Second class constructor
secondwindow::secondwindow(QWidget *parent):QWidget(parent){
   setWindowTitle("Open csv file");
   setFixedSize(600,900);
   QVBoxLayout* layout = new QVBoxLayout(this);
   //layout->addWidget(new QLabel("This is new window"));

   tableWidget=new QTableWidget(this);
   tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);   
   layout->addWidget(tableWidget);
  
   QPushButton* button=new QPushButton("Select CSV file");
   layout->addWidget(button);
   QPushButton* button_2=new QPushButton("Save to Database");
   layout->addWidget(button_2);
   connect(button,SIGNAL(clicked()),this,SLOT(openfilepicker()));
   connect(button_2,SIGNAL(clicked()),this,SLOT(connecttoDatabase()));
   connect(tableWidget,&QTableWidget::itemChanged,this,&secondwindow::onItemChanged);

   filePathLabel=new QLabel("No file selected");
   layout->addWidget(filePathLabel);
   setLayout(layout);
}

//Function to open file picker
void secondwindow::openfilepicker(){
   QString filePath = QFileDialog::getOpenFileName(this, "Open CSV File", QString(), "CSV Files (*.csv);;All Files (*)");
   QFileInfo fileInfo(filePath);
   QString basename=fileInfo.fileName();
        if (!filePath.isEmpty()) {
        filePathLabel->setText(basename);
            readCSV(filePath);
        }
        else 
        {filePathLabel->setText("No file selected");}           

}

//Function to read csv file
void secondwindow::readCSV(const QString& filePath) {
        QFile file(filePath);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qDebug() << "Could not open the file!";
            return;
        }
QTextStream in(&file);
QStringList csvlines;
while(!in.atEnd()){
    QString line=in.readLine();
    csvlines.append(line);
}
file.close();
populate_table(csvlines);
}

//Function to populate table 
void secondwindow::populate_table(const QStringList &csvlines){
 if (csvlines.isEmpty()){
    return;
 }
QStringList headers=csvlines[0].split(",");
tableWidget->setColumnCount(headers.size());
tableWidget->setHorizontalHeaderLabels(headers);
tableWidget->resizeColumnsToContents();
tableWidget->setContextMenuPolicy(Qt::CustomContextMenu);
connect(tableWidget,&QTableWidget::customContextMenuRequested,this,&secondwindow::showcontextmenu);

for(int i=1;i<csvlines.size();i++){
QStringList values=csvlines[i].split(",");
tableWidget->insertRow(tableWidget->rowCount());
for(int j=0;j<values.size();j++){
tableWidget->setItem(tableWidget->rowCount()-1, j,new QTableWidgetItem( values[j]));
}
}
connecttoDatabase();
}

//Function to open second window
void Window::slotbuttonclicked(){
secondwindow* Secondwindow=new secondwindow();
Secondwindow->show();
}

//Function to show context menu
void secondwindow::showcontextmenu(const QPoint &pos ){
QModelIndex index=tableWidget->indexAt(pos);
QMenu contextMenu;
contextMenu.setMinimumWidth(150);
contextMenu.setStyleSheet(
    "QMenu::item {padding:10px 20px;}"
);
if(index.isValid()){
QAction *copyAction=contextMenu.addAction("Copy");

QAction *deleteAction=contextMenu.addAction("Delete");

QAction *pasteAction=contextMenu.addAction("Paste");
QAction *colorrows=contextMenu.addAction("Color rows");

QAction *selectedAction=contextMenu.exec(tableWidget->viewport()->mapToGlobal(pos));
if(selectedAction==copyAction){
QString cellcontent=tableWidget->item(index.row(),index.column())->text();
QClipboard *clipboard=QGuiApplication::clipboard();
clipboard->setText(cellcontent);
}
else if(selectedAction==deleteAction){
int row=index.row();
for(int col=0;col<tableWidget->columnCount();col++){
tableWidget->removeRow(row);}
}
else if(selectedAction==pasteAction){
QClipboard *clipboard=QGuiApplication::clipboard();
QString clipboardcontent= clipboard->text();
tableWidget->item(index.row(),index.column())->setText(clipboardcontent);
}
else if (selectedAction==colorrows){
 QColor selectedcolor=QColorDialog::getColor(Qt::white,this,"Select row color");

 if(selectedcolor.isValid()){
   
    QList<QTableWidgetItem*> selecteditems=tableWidget->selectedItems();
    QSet<int> selectedrows; 
    for(QTableWidgetItem *item:selecteditems){
       selectedrows.insert(item->row());
    }
    for(int row:selectedrows){
    for(int col=0;col<tableWidget->columnCount();col++){
       QTableWidgetItem *item=tableWidget->item(row,col);
       item->setBackground(selectedcolor);
    }  }
 } }} }
 
 //Function to connect to Database
void secondwindow::connecttoDatabase(){
   QSqlDatabase db=QSqlDatabase::addDatabase("QSQLITE");
   db.setDatabaseName(QDir::currentPath() + "/data.db");
   if(!db.open()){
      qDebug()<<"Error:Unable to open database:"<<db.lastError().text();
      
   }
   else {qDebug()<<"Database connected";
   }
  createDatabaseTable();
  saveTableToDatabase();
}

// Function to create table in database
void secondwindow::createDatabaseTable(){
  QSqlQuery query;
  QString createtablequery="CREATE TABLE IF NOT EXISTS csv_data (id INTEGER PRIMARY KEY AUTOINCREMENT" ;

  for (int col=0;col<tableWidget->columnCount();col++){
   //QTableWidgetItem *headerItem=tableWidget->horizontalHeaderItem(col);
   createtablequery+=QString(", column%1 TEXT").arg(col+1);  }

   createtablequery+=")";
// Execute the query
if(!query.exec(createtablequery)){
   qDebug()<<"Failed to create table"<<query.lastError().text();
} 
else{
   qDebug()<<"Table created successfully with query:"<<createtablequery;
} }

//Function to save to database 
void secondwindow::saveTableToDatabase(){
   QSqlQuery query;
   for(int row=0;row<tableWidget->rowCount();row++){   
   QStringList columnNames;
   QStringList values;
   QStringList placeholders;
   for(int col=0;col<tableWidget->columnCount();col++){
      columnNames<<QString("column%1").arg(col+1);
      placeholders<<"?";
      QTableWidgetItem *item=tableWidget->item(row,col);
      values<<item->text();  
   }
   QString insertquery=QString("INSERT INTO csv_data(%1) VALUES(%2)").arg(columnNames.join(" ,")).arg(placeholders.join(", "));
   query.prepare(insertquery);
   for (const auto &value:values)
    {query.addBindValue(value);}
   if(!query.exec()){
     qDebug()<<"Failed to execute query for row"<<row<<":"<<query.lastError().text();
   }
   else {
      qDebug()<<"Query executed successfully";
   }
   }
}

//Function to save data automatically
void secondwindow::onItemChanged(QTableWidgetItem *item)
{  QSqlQuery query;
   int row=item->row();
   int column=item->column();
   QString newValue=item->text();
   int id=row+1;
   QString columnName=QString("column%1").arg(column+1);
   QString updatequery=QString("UPDATE csv_data SET %1= :value WHERE ID= :id ").arg(columnName);
   query.prepare(updatequery);
   query.bindValue(":id",id);
   query.bindValue(":value",newValue);
   if (!query.exec()){
      qDebug()<<"Update query not successful"<<query.lastError().text();
   }
}