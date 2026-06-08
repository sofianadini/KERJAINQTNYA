#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QMessageBox>
#include <QComboBox>
#include <QLabel>
#include <QProgressBar>
#include <QInputDialog>
#include <QFile>
#include <QTextStream>
#include <QGroupBox>
#include <QFrame>
#include <QDebug>
#include <QLocale>

#include <vector>
#include <algorithm>
#include <functional>

using namespace std;

namespace Finance
{
    struct Transaksi
    {
        QString tipe;
        QString kategori;
        QString keterangan;
        double jumlah;
    };

    inline QString formatRupiah(
        double value)
    {
        return QLocale(
            QLocale::Indonesian)
            .toCurrencyString(
                value,
                "Rp ");
    }

    template<typename T>
    T tambah(
        T a,
        T b)
    {
        return a + b;
    }

    Transaksi buatTransaksi(
        const QString &tipe,
        const QString &kategori,
        const QString &keterangan,
        double jumlah)
    {
        return
        {
            tipe,
            kategori,
            keterangan,
            jumlah
        };
    }

    Transaksi buatTransaksi(
        const QString &tipe,
        double jumlah)
    {
        return
        {
            tipe,
            "Umum",
            "Tanpa Keterangan",
            jumlah
        };
    }

    void prosesTransaksi(
        const Transaksi &trx,
        function<void(
            const Transaksi&)> callback)
    {
        callback(trx);
    }
}

class PengelolaKeuangan :
    public QWidget
{
private:

    vector<
        Finance::Transaksi>
        daftarTransaksi;

    double saldoKebutuhan;
    double saldoTabungan;
    double targetTabungan;

    QLabel *lblKebutuhan;
    QLabel *lblTabungan;
    QLabel *lblTotal;
    QLabel *lblTarget;

    QProgressBar *progressBar;

    QLineEdit *searchEdit;

    QTableWidget *table;

    QPushButton *btnTambahPemasukan;
    QPushButton *btnTambahPengeluaran;
    QPushButton *btnTarget;
    QPushButton *btnCari;
    QPushButton *btnSort;
    QPushButton *btnStatistik;
    QPushButton *btnRingkasan;

public:

    PengelolaKeuangan(
        QWidget *parent = nullptr)
        : QWidget(parent)
    {
        saldoKebutuhan = 0;
        saldoTabungan = 0;
        targetTabungan = 0;

        setWindowTitle(
            "Pengelola Keuangan Harian Pro");

        resize(
            1300,
            800);

        QVBoxLayout *mainLayout =
            new QVBoxLayout(this);

        QLabel *title =
            new QLabel(
                "PENGELOLA KEUANGAN HARIAN PRO");

        title->setAlignment(
            Qt::AlignCenter);

        title->setStyleSheet(
            "font-size:28px;"
            "font-weight:bold;"
            "padding:15px;"
        );

        mainLayout->addWidget(
            title);
                QHBoxLayout *cardLayout =
            new QHBoxLayout();

        lblKebutuhan =
            new QLabel();

        lblTabungan =
            new QLabel();

        lblTotal =
            new QLabel();

        QString cardStyle =
            "background:white;"
            "border:2px solid #dddddd;"
            "border-radius:15px;"
            "padding:20px;"
            "font-size:18px;"
            "font-weight:bold;"
            "min-height:90px;";

        lblKebutuhan->setStyleSheet(
            cardStyle);

        lblTabungan->setStyleSheet(
            cardStyle);

        lblTotal->setStyleSheet(
            cardStyle);

        cardLayout->addWidget(
            lblKebutuhan);

        cardLayout->addWidget(
            lblTabungan);

        cardLayout->addWidget(
            lblTotal);

        mainLayout->addLayout(
            cardLayout);

        QLabel *progressTitle =
            new QLabel(
                "Progress Target Tabungan");

        progressTitle->setStyleSheet(
            "font-size:18px;"
            "font-weight:bold;"
        );

        mainLayout->addWidget(
            progressTitle);

        progressBar =
            new QProgressBar();

        progressBar->setValue(0);

        progressBar->setMinimumHeight(
            30);

        mainLayout->addWidget(
            progressBar);

        lblTarget =
            new QLabel(
                "Target : Rp 0");

        lblTarget->setStyleSheet(
            "font-size:16px;"
        );

        mainLayout->addWidget(
            lblTarget);

        QHBoxLayout *searchLayout =
            new QHBoxLayout();

        QLabel *lblCari =
            new QLabel(
                "Cari:");

        searchEdit =
            new QLineEdit();

        searchEdit->setPlaceholderText(
            "Cari transaksi..."
        );

        searchLayout->addWidget(
            lblCari);

        searchLayout->addWidget(
            searchEdit);

        mainLayout->addLayout(
            searchLayout);

        table =
            new QTableWidget();

        table->setColumnCount(4);

        table->setHorizontalHeaderLabels(
        {
            "Tipe",
            "Kategori",
            "Keterangan",
            "Jumlah"
        });

        table->horizontalHeader()
             ->setSectionResizeMode(
                 QHeaderView::Stretch);

        table->setAlternatingRowColors(
            true);

        table->setSelectionBehavior(
            QAbstractItemView::
            SelectRows);

        table->setEditTriggers(
            QAbstractItemView::
            NoEditTriggers);

        mainLayout->addWidget(
            table);

        QHBoxLayout *buttonLayout =
            new QHBoxLayout();

        btnTambahPemasukan =
            new QPushButton(
                "Tambah Pemasukan");

        btnTambahPengeluaran =
            new QPushButton(
                "Tambah Pengeluaran");

        btnTarget =
            new QPushButton(
                "Target");

        btnCari =
            new QPushButton(
                "Cari");

        btnSort =
            new QPushButton(
                "Sort");

        btnStatistik =
            new QPushButton(
                "Statistik");

        btnRingkasan =
            new QPushButton(
                "Ringkasan");

        QString buttonStyle =
            "QPushButton{"
            "background:#3498db;"
            "color:white;"
            "font-weight:bold;"
            "padding:10px;"
            "border-radius:10px;"
            "}"
            "QPushButton:hover{"
            "background:#2980b9;"
            "}";

        btnTambahPemasukan
            ->setStyleSheet(
                buttonStyle);

        btnTambahPengeluaran
            ->setStyleSheet(
                buttonStyle);

        btnTarget
            ->setStyleSheet(
                buttonStyle);

        btnCari
            ->setStyleSheet(
                buttonStyle);

        btnSort
            ->setStyleSheet(
                buttonStyle);

        btnStatistik
            ->setStyleSheet(
                buttonStyle);

        btnRingkasan
            ->setStyleSheet(
                buttonStyle);

        buttonLayout->addWidget(
            btnTambahPemasukan);

        buttonLayout->addWidget(
            btnTambahPengeluaran);

        buttonLayout->addWidget(
            btnTarget);

        buttonLayout->addWidget(
            btnCari);

        buttonLayout->addWidget(
            btnSort);

        buttonLayout->addWidget(
            btnStatistik);

        buttonLayout->addWidget(
            btnRingkasan);

        mainLayout->addLayout(
            buttonLayout);
                connect(
            btnTambahPemasukan,
            &QPushButton::clicked,
            this,
            &PengelolaKeuangan::
            tambahPemasukan);

        connect(
            btnTambahPengeluaran,
            &QPushButton::clicked,
            this,
            &PengelolaKeuangan::
            tambahPengeluaran);

        connect(
            btnTarget,
            &QPushButton::clicked,
            this,
            &PengelolaKeuangan::
            setTargetTabungan);

        connect(
            btnCari,
            &QPushButton::clicked,
            this,
            &PengelolaKeuangan::
            cariTransaksi);

        connect(
            btnSort,
            &QPushButton::clicked,
            this,
            &PengelolaKeuangan::
            sortTransaksi);

        connect(
            btnStatistik,
            &QPushButton::clicked,
            this,
            &PengelolaKeuangan::
            lihatStatistik);

        connect(
            btnRingkasan,
            &QPushButton::clicked,
            this,
            &PengelolaKeuangan::
            ringkasanTransaksi);

        loadData();

        refreshDashboard();
    }

private:

    void refreshDashboard()
    {
        lblKebutuhan->setText(
            QString(
            "Saldo Kebutuhan\n%1")
            .arg(
                Finance::
                formatRupiah(
                    saldoKebutuhan)));

        lblTabungan->setText(
            QString(
            "Saldo Tabungan\n%1")
            .arg(
                Finance::
                formatRupiah(
                    saldoTabungan)));

        lblTotal->setText(
            QString(
            "Total Saldo\n%1")
            .arg(
                Finance::
                formatRupiah(
                    saldoKebutuhan +
                    saldoTabungan)));

        lblTarget->setText(
            QString(
            "Target Tabungan : %1")
            .arg(
                Finance::
                formatRupiah(
                    targetTabungan)));

        int progress = 0;

        if(targetTabungan > 0)
        {
            progress =
                static_cast<int>(
                (saldoTabungan /
                targetTabungan)
                * 100);

            if(progress > 100)
                progress = 100;
        }

        progressBar->setValue(
            progress);

        tampilkanTransaksi();
    }

    void tampilkanTransaksi()
    {
        table->setRowCount(
            daftarTransaksi.size());

        for(
            int i = 0;
            i < daftarTransaksi.size();
            i++)
        {
            table->setItem(
                i,
                0,
                new QTableWidgetItem(
                    daftarTransaksi[i]
                    .tipe));

            table->setItem(
                i,
                1,
                new QTableWidgetItem(
                    daftarTransaksi[i]
                    .kategori));

            table->setItem(
                i,
                2,
                new QTableWidgetItem(
                    daftarTransaksi[i]
                    .keterangan));

            table->setItem(
                i,
                3,
                new QTableWidgetItem(
                    Finance::
                    formatRupiah(
                    daftarTransaksi[i]
                    .jumlah)));
        }
    }

    void simpanData()
    {
        QFile file(
            "data.txt");

        if(file.open(
            QIODevice::WriteOnly))
        {
            QTextStream out(
                &file);

            for(auto &t :
                daftarTransaksi)
            {
                out
                << t.tipe << ";"
                << t.kategori << ";"
                << t.keterangan << ";"
                << t.jumlah << "\n";
            }
        }
    }

    void loadData()
    {
        QFile file(
            "data.txt");

        if(file.open(
            QIODevice::ReadOnly))
        {
            QTextStream in(
                &file);

            while(!in.atEnd())
            {
                QString line =
                    in.readLine();

                QStringList data =
                    line.split(";");

                if(data.size() == 4)
                {
                    daftarTransaksi
                    .push_back(
                    {
                        data[0],
                        data[1],
                        data[2],
                        data[3]
                        .toDouble()
                    });
                }
            }
        }
    }
        void tambahPemasukan()
    {
        bool ok;

        QString sumber =
            QInputDialog::getText(
                this,
                "Tambah Pemasukan",
                "Sumber Pemasukan:",
                QLineEdit::Normal,
                "",
                &ok);

        if(!ok || sumber.isEmpty())
            return;

        double nominal =
            QInputDialog::getDouble(
                this,
                "Tambah Pemasukan",
                "Nominal:",
                0,
                0);

        if(nominal <= 0)
            return;

        QString metode =
            QInputDialog::getItem(
                this,
                "Metode",
                "Pilih Metode:",
                {
                    "Sistem 60/40",
                    "Langsung Tabungan"
                },
                0,
                false,
                &ok);

        if(!ok)
            return;

        if(metode ==
           "Sistem 60/40")
        {
            saldoKebutuhan +=
                nominal * 0.6;

            saldoTabungan +=
                nominal * 0.4;
        }
        else
        {
            saldoTabungan +=
                nominal;
        }

        daftarTransaksi.push_back(
        {
            "Pemasukan",
            "Pemasukan",
            sumber,
            nominal
        });

        simpanData();

        refreshDashboard();

        QMessageBox::information(
            this,
            "Berhasil",
            "Pemasukan berhasil ditambahkan.");
    }

    void tambahPengeluaran()
    {
        bool ok;

        QString kategori =
            QInputDialog::getItem(
                this,
                "Kategori",
                "Pilih Kategori:",
                {
                    "Makan",
                    "Transportasi",
                    "Belanja",
                    "Hiburan",
                    "Pendidikan",
                    "Lainnya"
                },
                0,
                false,
                &ok);

        if(!ok)
            return;

        QString keterangan =
            QInputDialog::getText(
                this,
                "Keterangan",
                "Masukkan Keterangan:",
                QLineEdit::Normal,
                "",
                &ok);

        if(!ok)
            return;

        double jumlah =
            QInputDialog::getDouble(
                this,
                "Pengeluaran",
                "Jumlah:",
                0,
                0);

        if(jumlah <= 0)
            return;

        if(jumlah >
           saldoKebutuhan +
           saldoTabungan)
        {
            QMessageBox::warning(
                this,
                "Gagal",
                "Saldo tidak mencukupi!");

            return;
        }

        if(jumlah <=
           saldoKebutuhan)
        {
            saldoKebutuhan -=
                jumlah;
        }
        else
        {
            double sisa =
                jumlah -
                saldoKebutuhan;

            saldoKebutuhan = 0;

            saldoTabungan -=
                sisa;
        }

        daftarTransaksi.push_back(
        {
            "Pengeluaran",
            kategori,
            keterangan,
            jumlah
        });

        simpanData();

        refreshDashboard();

        QMessageBox::information(
            this,
            "Berhasil",
            "Pengeluaran berhasil ditambahkan.");
    }

    void setTargetTabungan()
    {
        targetTabungan =
            QInputDialog::getDouble(
                this,
                "Target Tabungan",
                "Masukkan Target:",
                targetTabungan,
                0);

        refreshDashboard();

        QMessageBox::information(
            this,
            "Target",
            "Target tabungan berhasil diperbarui.");
    }
        void lihatStatistik()
    {
        double totalPemasukan = 0;
        double totalPengeluaran = 0;

        for(const auto &t :
            daftarTransaksi)
        {
            if(t.tipe ==
               "Pemasukan")
            {
                totalPemasukan +=
                    t.jumlah;
            }

            if(t.tipe ==
               "Pengeluaran")
            {
                totalPengeluaran +=
                    t.jumlah;
            }
        }

        QString hasil =
            QString(
            "STATISTIK KEUANGAN\n\n"
            "Total Pemasukan : %1\n"
            "Total Pengeluaran : %2\n"
            "Saldo Saat Ini : %3")
            .arg(
                Finance::formatRupiah(
                    totalPemasukan))
            .arg(
                Finance::formatRupiah(
                    totalPengeluaran))
            .arg(
                Finance::formatRupiah(
                    saldoKebutuhan +
                    saldoTabungan));

        QMessageBox::information(
            this,
            "Statistik",
            hasil);
    }

    void cariTransaksi()
    {
        QString keyword =
            searchEdit->text();

        if(keyword.isEmpty())
        {
            tampilkanTransaksi();
            return;
        }

        table->setRowCount(0);

        int row = 0;

        for(const auto &t :
            daftarTransaksi)
        {
            if(t.keterangan.contains(
                keyword,
                Qt::CaseInsensitive)
                ||
               t.kategori.contains(
                keyword,
                Qt::CaseInsensitive))
            {
                table->insertRow(
                    row);

                table->setItem(
                    row,
                    0,
                    new QTableWidgetItem(
                        t.tipe));

                table->setItem(
                    row,
                    1,
                    new QTableWidgetItem(
                        t.kategori));

                table->setItem(
                    row,
                    2,
                    new QTableWidgetItem(
                        t.keterangan));

                table->setItem(
                    row,
                    3,
                    new QTableWidgetItem(
                        Finance::formatRupiah(
                            t.jumlah)));

                row++;
            }
        }

        if(row == 0)
        {
            QMessageBox::information(
                this,
                "Pencarian",
                "Data tidak ditemukan.");
        }
    }

    void sortTransaksi()
    {
        sort(
            daftarTransaksi.begin(),
            daftarTransaksi.end(),

            [](const Finance::Transaksi &a,
               const Finance::Transaksi &b)
        {
            return a.jumlah >
                   b.jumlah;
        });

        tampilkanTransaksi();

        QMessageBox::information(
            this,
            "Sort",
            "Data berhasil diurutkan berdasarkan nominal terbesar.");
    }

    void ringkasanTransaksi()
    {
        int pemasukan = 0;
        int pengeluaran = 0;

        for(const auto &t :
            daftarTransaksi)
        {
            if(t.tipe ==
               "Pemasukan")
            {
                pemasukan++;
            }

            if(t.tipe ==
               "Pengeluaran")
            {
                pengeluaran++;
            }
        }

        QString hasil =
            QString(
            "RINGKASAN TRANSAKSI\n\n"
            "Total Data : %1\n"
            "Jumlah Pemasukan : %2\n"
            "Jumlah Pengeluaran : %3")
            .arg(
                daftarTransaksi.size())
            .arg(
                pemasukan)
            .arg(
                pengeluaran);

        QMessageBox::information(
            this,
            "Ringkasan",
            hasil);
    }
};
int main(
    int argc,
    char *argv[])
{
    QApplication app(
        argc,
        argv);

    PengelolaKeuangan window;

    window.setStyleSheet(
        "background:#F5F1E8;"
    );

    window.show();

    return app.exec();
}