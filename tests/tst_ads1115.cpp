#include <QTest>

#include <Kanoop/pi/ads1115.h>

class TstAds1115 : public QObject
{
    Q_OBJECT

private slots:
    void configWordMatchesTheDatasheetLayout()
    {
        // OS=1, MUX=100 (AIN0/GND), PGA=010 (2.048 V), MODE=1, DR=100 (128 SPS), COMP_QUE=11
        QCOMPARE(Ads1115::configWord(Ads1115::Input::Ain0, Ads1115::FullScale::Volts2_048, Ads1115::DataRate::Sps128),
                 static_cast<quint16>(0xC583));
    }

    void configWordCarriesDifferentialInputsAndOtherRates()
    {
        // OS=1, MUX=011 (AIN2-AIN3), PGA=101 (0.256 V), MODE=1, DR=111 (860 SPS), COMP_QUE=11
        QCOMPARE(Ads1115::configWord(Ads1115::Input::Ain2MinusAin3, Ads1115::FullScale::Volts0_256, Ads1115::DataRate::Sps860),
                 static_cast<quint16>(0xBBE3));
    }

    void fullScaleForAcceptsOnlyTheSixRanges()
    {
        Ads1115::FullScale fullScale = Ads1115::FullScale::Volts6_144;
        QVERIFY(Ads1115::fullScaleFor(2.048, fullScale));
        QCOMPARE(fullScale, Ads1115::FullScale::Volts2_048);
        QVERIFY(Ads1115::fullScaleFor(0.256, fullScale));
        QCOMPARE(fullScale, Ads1115::FullScale::Volts0_256);
        QVERIFY(Ads1115::fullScaleFor(3.3, fullScale) == false);
    }

    void countsToVoltsScalesAgainstTheFullRange()
    {
        QCOMPARE(Ads1115::countsToVolts(0, Ads1115::FullScale::Volts2_048), 0.0);
        QCOMPARE(Ads1115::countsToVolts(16384, Ads1115::FullScale::Volts2_048), 1.024);
        QCOMPARE(Ads1115::countsToVolts(-32768, Ads1115::FullScale::Volts4_096), -4.096);
    }

    void conversionMillisecondsCoversASlowOscillator()
    {
        QCOMPARE(Ads1115::conversionMilliseconds(Ads1115::DataRate::Sps128), 10);
        QCOMPARE(Ads1115::conversionMilliseconds(Ads1115::DataRate::Sps8), 139);
        QCOMPARE(Ads1115::conversionMilliseconds(Ads1115::DataRate::Sps860), 3);
    }

    void transfersFailCleanlyWithNoBus()
    {
        Ads1115 converter(99);
        QVERIFY(converter.startConversion(Ads1115::Input::Ain0, Ads1115::FullScale::Volts2_048, Ads1115::DataRate::Sps128) == false);
        QVERIFY(converter.errorText().contains("/dev/i2c-99"));
        QVERIFY(converter.device().isOpen() == false);
    }
};

QTEST_MAIN(TstAds1115)
#include "tst_ads1115.moc"
