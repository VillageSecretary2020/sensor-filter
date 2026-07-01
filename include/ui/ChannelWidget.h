#ifndef CHANNELWIDGET_H
#define CHANNELWIDGET_H

// 新增Qt基础控件头
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QCheckBox>
#include <QMouseEvent>

#include "../include/data/ChannelData.h"
#include "../3rdparty/qcustomplot/qcustomplot.h"

class ChannelWidget : public QWidget {
  Q_OBJECT
public:
  explicit ChannelWidget(int chIdx, QWidget *parent = 0);
  void updateData(double xTick, const ChannelFilterData &data);
  void clearAll();
  void setMaximizePlot(bool max);
signals:
  void sigDoubleClickPlot(int ch);
private slots:
  void slotPlotDoubleClick(QMouseEvent *ev);

private:
  int m_chIdx;
  QCustomPlot *m_plot;
  QCheckBox *m_checkRaw;
  QCheckBox *m_checkEma;
  QCheckBox *m_checkBt;
  QCheckBox *m_checkMed;
  QCheckBox *m_checkFft;
  QCheckBox *m_checkEma2;

  QLabel *m_labRawVal;
  QLabel *m_labEmaVal;
  QLabel *m_labBtVal;
  QLabel *m_labMedVal;
  QLabel *m_labFftVal;
  QLabel *m_labEma2Val;

  QLabel *m_labRawInt;
  QLabel *m_labEmaInt;
  QLabel *m_labBtInt;
  QLabel *m_labMedInt;
  QLabel *m_labFftInt;
  QLabel *m_labEma2Int;

  QVector<double> m_xBuf;
  QVector<double> m_yRaw;
  QVector<double> m_yEma;
  QVector<double> m_yBt;
  QVector<double> m_yMed;
  QVector<double> m_yFft;
  QVector<double> m_yEma2;

  double m_intRaw, m_intEma, m_intBt, m_intMed, m_intFft, m_intEma2;
  const int MAX_POINT;
  bool m_isMaxPlot;
};
#endif
