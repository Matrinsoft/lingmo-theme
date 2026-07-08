#include <QtTest/QtTest>
#include <QQmlEngine>
#include <QQmlComponent>
#include <QSignalSpy>

class tst_QmlImport : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void initTestCase();
    void qmlSingletonExists();
    void qmlSingletonProperties();

private:
    QQmlEngine *m_engine = nullptr;
};

void tst_QmlImport::initTestCase()
{
    m_engine = new QQmlEngine(this);
    m_engine->addImportPath(QStringLiteral(QML_IMPORT_PATH));
}

void tst_QmlImport::qmlSingletonExists()
{
    QQmlComponent component(m_engine);
    component.setData(QByteArray(R"(
        import QtQml
        import LingmoTheme 1.0

        QtObject {
            property var t: Theme
        }
    )"), QUrl());

    QVERIFY2(component.status() != QQmlComponent::Error,
             qPrintable(component.errorString()));

    QScopedPointer<QObject> obj(component.create());
    QVERIFY(!obj.isNull());
}

void tst_QmlImport::qmlSingletonProperties()
{
    QQmlComponent component(m_engine);
    component.setData(QByteArray(R"(
        import QtQml
        import LingmoTheme 1.0

        QtObject {
            property string scheme: Theme.colorScheme
            property string name: Theme.themeName
            property color accent: Theme.accentColor
        }
    )"), QUrl());

    QVERIFY2(component.status() != QQmlComponent::Error,
             qPrintable(component.errorString()));

    QScopedPointer<QObject> obj(component.create());
    QVERIFY(!obj.isNull());
    QCOMPARE(obj->property("scheme").toString(), QString::number(0));
}

QTEST_MAIN(tst_QmlImport)
#include "tst_QmlImport.moc"
