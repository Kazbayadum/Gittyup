//
//          Copyright (c) 2016, Scientific Toolworks, Inc.
//
// This software is licensed under the MIT License. The LICENSE.md file
// describes the conditions under which this software may be distributed.
//
// Author: Jason Haslam
//

#include "Test.h"
#include "dialogs/NewBranchDialog.h"
#include "ui/MainWindow.h"
#include "ui/RepoView.h"
#include <QPointer>

using namespace Test;
using namespace QTest;

class TestMainWindow : public QObject {
  Q_OBJECT

private slots:
  void initTestCase();
  void show();
  void closeWithDialog();
  void cleanupTestCase();

private:
  ScratchRepository mRepo;
  MainWindow *mWindow = nullptr;
};

void TestMainWindow::initTestCase() { mWindow = new MainWindow(mRepo); }

void TestMainWindow::show() {
  mWindow->show();
  QVERIFY(qWaitForWindowActive(mWindow));
}

void TestMainWindow::closeWithDialog() {
  ScratchRepository repo;
  QPointer<MainWindow> window = new MainWindow(repo);
  window->show();
  QVERIFY(qWaitForWindowActive(window));

  // A dialog of the view has the focus.
  window->currentView()->promptToCreateBranch();
  NewBranchDialog *dialog = window->findChild<NewBranchDialog *>();
  QVERIFY(dialog);
  QTRY_VERIFY(dialog->isActiveWindow());

  // The dialog is deleted with the view, and the focus changes while the
  // view is being deleted.
  window->close();
  QTRY_VERIFY(!window);
}

void TestMainWindow::cleanupTestCase() { mWindow->close(); }

TEST_MAIN(TestMainWindow)

#include "main_window.moc"
