#include "custom.h"
#include "file_tab.h"
#include "file_vf.h"
#include "main.h"
#include "math_exprcheck.h"

#include <QtTest>

class TestP4 : public QObject
{
    Q_OBJECT

  private:
    QTemporaryDir dir_;

    QString write(const QString &name, const QByteArray &content)
    {
        QFile file(dir_.filePath(name));
        if (!file.open(QIODevice::WriteOnly) || file.write(content) < 0)
            qFatal("cannot write %s", qPrintable(file.fileName()));
        return file.fileName();
    }

    // a Poincare-Lyapunov (1,1) study of x' = y, y' = -x
    static QByteArray inp(const QByteArray &params = "0\n",
                          const QByteArray &xdot = "y")
    {
        return "0\n0\n8\n1/100\n0\n6\n0\n0\n4\n1\n1\n" + xdot +
               "\n-x\n0\n" + params;
    }

    static bool load(QInputVF &vf, const QString &path)
    {
        vf.filename_ = path;
        return vf.load();
    }

  private slots:
    void initTestCase()
    {
        QVERIFY(dir_.isValid());
        g_cmdLine_AutoExit = true; // no message boxes
        g_ThisVF = new QInputVF();
    }

    void cleanupTestCase()
    {
        delete g_ThisVF;
        g_ThisVF = nullptr;
    }

    void loadsValidFile()
    {
        QInputVF vf;
        QVERIFY(load(vf, write("ok.inp", inp("1\na\n2\n"))));
        QCOMPARE(vf.numparams_, 1);
        QCOMPARE(vf.parlabel_[0], QString("a"));
        QCOMPARE(vf.parvalue_[0], QString("2"));
        QVERIFY(vf.checkExpressions());
    }

    void rejectsBadParameterCount_data()
    {
        QTest::addColumn<QByteArray>("count");
        QTest::newRow("one too many") << QByteArray("100");
        QTest::newRow("huge") << QByteArray("2000000000");
        QTest::newRow("negative") << QByteArray("-1");
    }

    void rejectsBadParameterCount()
    {
        QFETCH(QByteArray, count);
        QByteArray params{count + "\n"};
        for (int i = 0; i < MAXNUMPARAMS + 1; ++i)
            params += "a\n1\n";
        QInputVF vf;
        QVERIFY(!load(vf, write("count.inp", inp(params))));
    }

    void acceptsEmptyParameterSlot()
    {
        QInputVF vf;
        QVERIFY(load(vf, write("empty.inp", inp("1\n(null)\n(null)\n"))));
        QVERIFY(vf.checkExpressions());
    }

    void rejectsBadWeights()
    {
        QInputVF vf;
        QByteArray content{inp()};
        content.replace("\n4\n1\n1\n", "\n4\n0\n1\n");
        QVERIFY(!load(vf, write("weights.inp", content)));
    }

    void missingPrecisionIsNotInherited()
    {
        QInputVF vf;
        QVERIFY(load(vf, write("with.inp", inp("0\n12\n"))));
        QCOMPARE(vf.precision0_, 12);
        QVERIFY(load(vf, write("without.inp", inp())));
        QCOMPARE(vf.precision0_, DEFAULTPRECISION0);
    }

    void survivesTruncatedInput()
    {
        const QByteArray content{inp("2\na\n1\nb\n2\n12\n")};
        for (int size = 0; size < content.size(); ++size) {
            QInputVF vf;
            load(vf, write("cut.inp", content.left(size)));
        }
    }

    void acceptsExpressions_data()
    {
        QTest::addColumn<QString>("expr");
        const char *good[]{"y",
                           "-x+a*x^2",
                           "x**2 - 3.5e-4*y",
                           "(1/2)*x*(y-1)",
                           "sqrt(2)*x+exp(1)",
                           "Pi*sin(a_1)",
                           "1.E5*x",
                           "2.5e+3*x-.5*y",
                           ""};
        for (const char *expr : good)
            QTest::newRow(expr) << QString(expr);
    }

    void acceptsExpressions()
    {
        QFETCH(QString, expr);
        QCOMPARE(p4ExpressionError(expr, {"a", "a_1"}), QString());
    }

    void rejectsExpressions_data()
    {
        QTest::addColumn<QString>("expr");
        const char *bad[]{"system(\"calc\")",
                          "ssystem (x)",
                          "x:quit",
                          "x;y",
                          "`system`(x)",
                          "(ssystem)(x)",
                          "kernelopts(x)",
                          "2system(x)",
                          "a[1]",
                          "x:=1",
                          "x\ny:",
                          "parse(x)",
                          "proc(x) x end",
                          "x@y",
                          "f~(x)",
                          "ssystem",
                          "b*x"};
        for (const char *expr : bad)
            QTest::newRow(expr) << QString(expr);
    }

    void rejectsExpressions()
    {
        QFETCH(QString, expr);
        QVERIFY(!p4ExpressionError(expr).isEmpty());
    }

    void refusesHostileFile()
    {
        QInputVF vf;
        QVERIFY(load(vf, write("cmd.inp", inp("0\n", "system(\"calc\")"))));
        QVERIFY(!vf.checkExpressions());
        QVERIFY(load(vf, write("par.inp", inp("1\na:quit\n1\n"))));
        QVERIFY(!vf.checkExpressions());
    }

    // every legitimate file must keep being accepted
    void acceptsRealFiles()
    {
        const QDir data(TEST_INP);
        const QStringList names{data.entryList(QStringList("*.inp"))};
        QVERIFY(!names.isEmpty());
        for (const QString &name : names) {
            QInputVF vf;
            QVERIFY2(load(vf, data.filePath(name)), qPrintable(name));
            QVERIFY2(vf.checkExpressions(), qPrintable(name));
        }
    }

    void parameterCannotSmuggleACommand()
    {
        QInputVF vf;
        // "sin(x)" would reach Maple as "sin_(x)" with sin_ := ssystem
        QVERIFY(load(vf, write("sin.inp", inp("1\nsin\nssystem\n", "sin(x)"))));
        QVERIFY(!vf.checkExpressions());
        QVERIFY(load(vf, write("val.inp", inp("1\na\nssystem\n"))));
        QVERIFY(!vf.checkExpressions());
        QVERIFY(load(vf, write("ref.inp", inp("2\na\n2\nb\na/3\n", "b*y"))));
        QVERIFY(vf.checkExpressions());
    }

    void readsTables_data()
    {
        QTest::addColumn<QString>("name");
        const QDir data(TEST_DATA);
        for (const QString &name :
             data.entryList(QDir::Dirs | QDir::NoDotAndDotDot))
            QTest::newRow(qPrintable(name)) << name;
    }

    void readsTables()
    {
        QFETCH(QString, name);
        QVERIFY(g_VFResults.readTables(QString(TEST_DATA "/") + name +
                                       "/case"));
    }

    void survivesDamagedTables_data() { readsTables_data(); }

    // Whatever the tables hold, reading and releasing them must not crash.
    void survivesDamagedTables()
    {
        QFETCH(QString, name);
        const QString source{QString(TEST_DATA "/") + name + "/case"};
        const QStringList suffixes{"_vec.tab", "_fin.tab", "_inf.tab"};

        QHash<QString, QByteArray> original;
        for (const QString &suffix : suffixes) {
            QFile file(source + suffix);
            if (file.open(QIODevice::ReadOnly))
                original[suffix] = file.readAll();
        }

        for (const QString &damaged : original.keys()) {
            for (auto it = original.cbegin(); it != original.cend(); ++it)
                write("t" + it.key(), it.value());

            const QByteArray content{original[damaged]};
            const int step{qMax(1, int(content.size()) / 150)};
            for (int at = 0; at < content.size(); at += step) {
                write("t" + damaged, content.left(at));
                g_VFResults.readTables(dir_.filePath("t"));
                write("t" + damaged, content.left(at) + " -7 x " +
                                         content.mid(at));
                g_VFResults.readTables(dir_.filePath("t"));
                write("t" + damaged, content.left(at) + " 2000000000 " +
                                         content.mid(at + 1));
                g_VFResults.readTables(dir_.filePath("t"));
            }
        }
    }
};

QTEST_MAIN(TestP4)
#include "tst_p4.moc"
