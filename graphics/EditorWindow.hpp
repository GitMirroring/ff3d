#ifndef EDITOR_WINDOW_HPP
#define EDITOR_WINDOW_HPP

#include <qmainwindow.h>
class QTextEdit;

class EditorWindow
  : public QMainWindow
{
  Q_OBJECT
public:
  EditorWindow();
  ~EditorWindow();

protected:
  void closeEvent(QCloseEvent* event);

private slots:
  void newFile();
  void choose();
  void load( const QString &fileName );
  void save();
  void saveAs();
  void print();

  void aboutff3d();
  void aboutQt();
  void aboutVtk();

private:
    QPrinter *printer;
    QTextEdit *e;
    QString filename;
};

#endif // EDITOR_WINDOW_HPP
