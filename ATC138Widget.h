#ifndef ATC138Widget_H
#define ATC138Widget_H

#include <SimCenterAppWidget.h>

class QLineEdit;
class QLabel;
class QSpinBox;
class QDoubleSpinBox;
class QCheckBox;
class QPushButton;
class GeneralInformationWidget;
class PelicunLossRepairContainer;

class ATC138Widget : public SimCenterAppWidget
{
    Q_OBJECT

public:
    ATC138Widget(QWidget *parent = 0);
    ~ATC138Widget();

    bool outputToJSON(QJsonObject &rvObject);
    bool inputFromJSON(QJsonObject &rvObject);
    bool outputAppDataToJSON(QJsonObject &jsonObj);
    bool inputAppDataFromJSON(QJsonObject &jsonObject);
    bool outputCitation(QJsonObject &jsonObject);

    void clear(void);

private slots:
    void handleTenantUnitBrowsePressed();
    void handleOptionalInputsBrowsePressed();
    void onTenantUnitCheckChanged(int state);
    void onOptionalInputsCheckChanged(int state);

    // General Information -> ATC138 sync
    void setNumStoriesAndHeight(int numFloors, double height);
    void setBuildingDimensions(double newWidth, double newDepth, double planArea);
    void onUnitLengthChanged(QString unitName);

    // ATC138 -> General Information sync
    void updateGIDimensions();
    void updateGIStories();

    // LossRepair -> ATC138 sync
    void setReplacementCost(QString median);

    // ATC138 -> LossRepair sync
    void updateLossRepairReplacementCost();

    // Recalculate derived fields
    void recalcTypStoryHeight();
    void recalcPlanArea();

private:
    double convertToFeet(double value, const QString &fromUnit);
    double convertFromFeet(double value, const QString &toUnit);
    QString getGeneralInputsFilePath();

    GeneralInformationWidget *theGI;
    PelicunLossRepairContainer *theLossRepair;
    QString currentLengthUnit;

    // GI-linked fields
    QLineEdit *lengthSide1LE;
    QLineEdit *lengthSide2LE;
    QLineEdit *numStoriesLE;
    QLineEdit *heightLE;
    QLabel *typStoryHtValueLabel;
    QLabel *planAreaValueLabel;

    // ATC138-specific fields
    QLineEdit *replacementCostLE;
    QSpinBox *numEntryDoorsSB;
    QDoubleSpinBox *typStructBayLengthDSB;
    QDoubleSpinBox *peakOccRateDSB;
    QDoubleSpinBox *engineeringCostRatioDSB;
    QSpinBox *numElevatorsSB;

    // Optional file inputs
    QCheckBox *useTenantUnitCB;
    QLineEdit *tenantUnitPathLE;
    QPushButton *tenantUnitBrowseBtn;

    QCheckBox *useOptionalInputsCB;
    QLineEdit *optionalInputsPathLE;
    QPushButton *optionalInputsBrowseBtn;

    // Guard against signal loops
    bool updatingGI;
    bool updatingLossRepair;
};

#endif // ATC138Widget_H
