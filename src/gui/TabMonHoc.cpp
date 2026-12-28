#include "TabMonHoc.h"
#include "Toast.h"
#include "UndoRedo.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QDialog>
#include <QFormLayout>
#include <QSpinBox>
#include <QDialogButtonBox>
#include <QKeyEvent>
#include <cstring>

TabMonHoc::TabMonHoc(QWidget *parent) : QWidget(parent) {
    setupUI();
    loadData();
}

void TabMonHoc::setupUI() {
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(16, 16, 16, 16);
    mainLayout->setSpacing(12);

    // Toolbar
    QHBoxLayout *toolLayout = new QHBoxLayout();
    
    searchEdit = new QLineEdit(this);
    searchEdit->setPlaceholderText("🔍 Tìm kiếm môn học theo mã hoặc tên...");
    searchEdit->setClearButtonEnabled(true);
    searchEdit->setMinimumHeight(36);
    connect(searchEdit, &QLineEdit::textChanged, this, &TabMonHoc::onSearchChanged);

    QPushButton *btnThem = new QPushButton("➕ Thêm Môn Học", this);
    btnThem->setMinimumHeight(36);
    btnThem->setStyleSheet("background-color: #be3142; color: white; font-weight: bold; border-radius: 6px; padding: 0 16px; border: 1px solid #991b1b;");
    connect(btnThem, &QPushButton::clicked, this, &TabMonHoc::onThemMonHoc);

    QPushButton *btnSua = new QPushButton("✏️ Hiệu Chỉnh", this);
    btnSua->setMinimumHeight(36);
    btnSua->setStyleSheet("background-color: #475569; color: white; font-weight: bold; border-radius: 6px; padding: 0 16px; border: 1px solid #334155;");
    connect(btnSua, &QPushButton::clicked, this, &TabMonHoc::onSuaMonHoc);

    QPushButton *btnXoa = new QPushButton("🗑️ Xóa Môn", this);
    btnXoa->setMinimumHeight(36);
    btnXoa->setStyleSheet("background-color: #ffffff; color: #be3142; font-weight: bold; border-radius: 6px; padding: 0 16px; border: 1.5px solid #be3142;");
    connect(btnXoa, &QPushButton::clicked, this, &TabMonHoc::onXoaMonHoc);

    toolLayout->addWidget(searchEdit, 2);
    toolLayout->addWidget(btnThem);
    toolLayout->addWidget(btnSua);
    toolLayout->addWidget(btnXoa);

    mainLayout->addLayout(toolLayout);

    // Table
    table = new QTableWidget(this);
    table->setColumnCount(6);
    table->setHorizontalHeaderLabels({"STT", "Mã Môn Học", "Tên Môn Học", "STC Lý Thuyết", "STC Thực Hành", "Tổng STC"});
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(4, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(5, QHeaderView::ResizeToContents);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setAlternatingRowColors(true);
    table->setStyleSheet(
        "QTableWidget { background-color: #ffffff; alternate-background-color: #f8fafc; color: #1e293b; } "
        "QTableWidget::item { color: #1e293b; } "
        "QTableWidget::item:selected { background-color: #fee2e2; color: #740d18; font-weight: 600; }"
    );
    table->verticalHeader()->setVisible(false);
    table->verticalHeader()->setDefaultSectionSize(34);
    table->installEventFilter(this);
    connect(table, &QTableWidget::cellDoubleClicked, this, &TabMonHoc::onSuaMonHoc);

    mainLayout->addWidget(table);

    // Status label
    statusLabel = new QLabel(this);
    statusLabel->setStyleSheet("color: #64748b; font-size: 13px; font-weight: 500;");
    mainLayout->addWidget(statusLabel);
}

bool TabMonHoc::eventFilter(QObject *obj, QEvent *event) {
    if (obj == table && event->type() == QEvent::KeyPress) {
        QKeyEvent *ke = static_cast<QKeyEvent*>(event);
        if (ke->key() == Qt::Key_Return || ke->key() == Qt::Key_Enter) {
            onSuaMonHoc();
            return true;
        }
    }
    return QWidget::eventFilter(obj, event);
}

void TabMonHoc::loadData() {
    DS_MonHoc &ds = AppData::instance().dsMH;
    if (ds.n == 0 || ds.root == nullptr) {
        table->setRowCount(0);
        statusLabel->setText("Danh sách môn học đang trống.");
        return;
    }

    TreeMonHoc *arr = new TreeMonHoc[ds.n];
    int idx = 0;
    InOrderTraversal(ds.root, arr, idx);
    if (idx > 1) {
        QuickSortMH(arr, 0, idx - 1);
    }

    hienThiDanhSach(arr, idx, searchEdit->text().trimmed());
    delete[] arr;
}

void TabMonHoc::hienThiDanhSach(TreeMonHoc* arr, int count, const QString &keyword) {
    // Chống chớp nháy: tạm dừng vẽ lại và chặn signal trong lúc nạp dữ liệu
    table->setUpdatesEnabled(false);
    table->blockSignals(true);

    QString key = keyword.toLower();

    // 1. Lọc trước các phần tử phù hợp mà không dùng STL vector
    int* matching = new int[count > 0 ? count : 1];
    int totalMatch = 0;

    for (int i = 0; i < count; i++) {
        QString ma = QString::fromUtf8(arr[i]->mh.MAMH);
        QString ten = QString::fromUtf8(arr[i]->mh.TENMH);

        if (key.isEmpty() || ma.toLower().contains(key) || ten.toLower().contains(key)) {
            matching[totalMatch++] = i;
        }
    }

    // 2. Thiết lập trước chính xác số dòng (tránh gọi insertRow liên tục gây giật lag)
    table->clearContents();
    table->setRowCount(totalMatch);

    for (int r = 0; r < totalMatch; r++) {
        int i = matching[r];
        QString ma = QString::fromUtf8(arr[i]->mh.MAMH);
        QString ten = QString::fromUtf8(arr[i]->mh.TENMH);

        table->setItem(r, 0, new QTableWidgetItem(QString::number(r + 1)));
        table->setItem(r, 1, new QTableWidgetItem(ma));
        table->setItem(r, 2, new QTableWidgetItem(ten));
        table->setItem(r, 3, new QTableWidgetItem(QString::number(arr[i]->mh.STCLT)));
        table->setItem(r, 4, new QTableWidgetItem(QString::number(arr[i]->mh.STCTH)));
        table->setItem(r, 5, new QTableWidgetItem(QString::number(arr[i]->mh.STCLT + arr[i]->mh.STCTH)));

        table->item(r, 0)->setTextAlignment(Qt::AlignCenter);
        table->item(r, 1)->setTextAlignment(Qt::AlignCenter);
        table->item(r, 3)->setTextAlignment(Qt::AlignCenter);
        table->item(r, 4)->setTextAlignment(Qt::AlignCenter);
        table->item(r, 5)->setTextAlignment(Qt::AlignCenter);
    }

    delete[] matching;

    // Kích hoạt lại vẽ và signal trong 1 chu kỳ duy nhất (Zero Flicker)
    table->blockSignals(false);
    table->setUpdatesEnabled(true);

    statusLabel->setText(QString("Hiển thị %1 / %2 môn học (sắp xếp tăng dần theo tên)").arg(totalMatch).arg(count));
}

void TabMonHoc::onSearchChanged(const QString &text) {
    DS_MonHoc &ds = AppData::instance().dsMH;
    if (ds.n == 0 || ds.root == nullptr) return;

    TreeMonHoc *arr = new TreeMonHoc[ds.n];
    int idx = 0;
    InOrderTraversal(ds.root, arr, idx);
    if (idx > 1) {
        QuickSortMH(arr, 0, idx - 1);
    }
    hienThiDanhSach(arr, idx, text.trimmed());
    delete[] arr;
}

void TabMonHoc::onThemMonHoc() {
    QDialog dlg(this);
    dlg.setWindowTitle("Thêm Môn Học Mới");
    dlg.resize(420, 260);

    QFormLayout *form = new QFormLayout(&dlg);
    form->setSpacing(10);

    QLineEdit *edtMa = new QLineEdit(&dlg);
    edtMa->setMaxLength(10);
    edtMa->setPlaceholderText("VD: CTDL, INT1414");

    QLineEdit *edtTen = new QLineEdit(&dlg);
    edtTen->setMaxLength(50);
    edtTen->setPlaceholderText("VD: Cau truc du lieu va giai thuat");

    QSpinBox *spnLT = new QSpinBox(&dlg);
    spnLT->setRange(0, 10);
    spnLT->setValue(3);

    QSpinBox *spnTH = new QSpinBox(&dlg);
    spnTH->setRange(0, 10);
    spnTH->setValue(1);

    form->addRow("Mã môn học (C10):", edtMa);
    form->addRow("Tên môn học (C50):", edtTen);
    form->addRow("Số TC lý thuyết:", spnLT);
    form->addRow("Số TC thực hành:", spnTH);

    QDialogButtonBox *btnBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
    form->addRow(btnBox);

    connect(btnBox, &QDialogButtonBox::accepted, [&]() {
        QString ma = edtMa->text().trimmed().toUpper();
        QString ten = edtTen->text().trimmed();

        if (ma.isEmpty()) {
            QMessageBox::warning(&dlg, "Lỗi nhập liệu", "Mã môn học không được để trống!");
            return;
        }
        if (ten.isEmpty()) {
            QMessageBox::warning(&dlg, "Lỗi nhập liệu", "Tên môn học không được để trống!");
            return;
        }
        if (spnLT->value() + spnTH->value() == 0) {
            QMessageBox::warning(&dlg, "Lỗi nhập liệu", "Tổng số tín chỉ (LT + TH) phải lớn hơn 0!");
            return;
        }

        DS_MonHoc &ds = AppData::instance().dsMH;
        char cMa[11];
        strncpy(cMa, ma.toUtf8().constData(), sizeof(cMa) - 1);
        cMa[sizeof(cMa) - 1] = '\0';
        ChuanHoaMa(cMa);

        if (TimMonHoc(ds.root, cMa) != nullptr) {
            QMessageBox::warning(&dlg, "Trùng khóa", QString("Mã môn học '%1' đã tồn tại trên hệ thống!").arg(cMa));
            return;
        }

        MonHoc mh;
        strcpy(mh.MAMH, cMa);
        strncpy(mh.TENMH, ten.toUtf8().constData(), sizeof(mh.TENMH) - 1);
        mh.TENMH[sizeof(mh.TENMH) - 1] = '\0';
        ChuanHoaTen(mh.TENMH);
        mh.STCLT = spnLT->value();
        mh.STCTH = spnTH->value();

        ThemMonHoc(ds.root, mh, ds.n);
        AppData::instance().save();

        UndoAction act;
        act.type = ACTION_THEM_MON_HOC;
        snprintf(act.description, sizeof(act.description), "Thêm môn học '%s'", mh.MAMH);
        act.mhData = mh;
        UndoRedoManager::instance().recordAction(act);

        dlg.accept();
    });

    connect(btnBox, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    if (dlg.exec() == QDialog::Accepted) {
        loadData();
        Toast::showSuccess(this, "Đã thêm môn học mới! (Tự động lưu)");
    }
}

void TabMonHoc::onSuaMonHoc() {
    int row = table->currentRow();
    if (row < 0) {
        Toast::showInfo(this, "Vui lòng chọn một môn học trên bảng để hiệu chỉnh!");
        return;
    }

    QString maHienTai = table->item(row, 1)->text();
    char cMa[11];
    strncpy(cMa, maHienTai.toUtf8().constData(), sizeof(cMa) - 1);
    cMa[sizeof(cMa) - 1] = '\0';

    DS_MonHoc &ds = AppData::instance().dsMH;
    TreeMonHoc node = TimMonHoc(ds.root, cMa);
    if (!node) {
        QMessageBox::warning(this, "Lỗi", "Không tìm thấy môn học!");
        return;
    }

    QDialog dlg(this);
    dlg.setWindowTitle(QString("Hiệu Chỉnh Môn Học - %1").arg(cMa));
    dlg.resize(420, 240);

    QFormLayout *form = new QFormLayout(&dlg);
    form->setSpacing(10);

    QLineEdit *edtMa = new QLineEdit(cMa, &dlg);
    edtMa->setReadOnly(true);
    edtMa->setStyleSheet("background-color: #f1f5f9; color: #475569;");

    QLineEdit *edtTen = new QLineEdit(QString::fromUtf8(node->mh.TENMH), &dlg);
    edtTen->setMaxLength(50);

    QSpinBox *spnLT = new QSpinBox(&dlg);
    spnLT->setRange(0, 10);
    spnLT->setValue(node->mh.STCLT);

    QSpinBox *spnTH = new QSpinBox(&dlg);
    spnTH->setRange(0, 10);
    spnTH->setValue(node->mh.STCTH);

    form->addRow("Mã môn học:", edtMa);
    form->addRow("Tên môn học mới:", edtTen);
    form->addRow("Số TC lý thuyết:", spnLT);
    form->addRow("Số TC thực hành:", spnTH);

    QDialogButtonBox *btnBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
    form->addRow(btnBox);

    connect(btnBox, &QDialogButtonBox::accepted, [&]() {
        QString ten = edtTen->text().trimmed();
        if (ten.isEmpty()) {
            QMessageBox::warning(&dlg, "Lỗi nhập liệu", "Tên môn học không được để trống!");
            return;
        }
        if (spnLT->value() + spnTH->value() == 0) {
            QMessageBox::warning(&dlg, "Lỗi nhập liệu", "Tổng số tín chỉ (LT + TH) phải lớn hơn 0!");
            return;
        }

        MonHoc mhOld = node->mh;

        strncpy(node->mh.TENMH, ten.toUtf8().constData(), sizeof(node->mh.TENMH) - 1);
        node->mh.TENMH[sizeof(node->mh.TENMH) - 1] = '\0';
        ChuanHoaTen(node->mh.TENMH);
        node->mh.STCLT = spnLT->value();
        node->mh.STCTH = spnTH->value();

        UndoAction act;
        act.type = ACTION_SUA_MON_HOC;
        snprintf(act.description, sizeof(act.description), "Hiệu chỉnh môn '%s'", node->mh.MAMH);
        act.mhData = node->mh;
        act.mhOldData = mhOld;
        UndoRedoManager::instance().recordAction(act);

        AppData::instance().save();
        dlg.accept();
    });

    connect(btnBox, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    if (dlg.exec() == QDialog::Accepted) {
        loadData();
        Toast::showSuccess(this, "Đã cập nhật môn học! (Tự động lưu)");
    }
}

void TabMonHoc::onXoaMonHoc() {
    int row = table->currentRow();
    if (row < 0) {
        Toast::showInfo(this, "Vui lòng chọn môn học cần xóa trên bảng!");
        return;
    }

    QString maHienTai = table->item(row, 1)->text();
    QString tenHienTai = table->item(row, 2)->text();
    char cMa[11];
    strncpy(cMa, maHienTai.toUtf8().constData(), sizeof(cMa) - 1);
    cMa[sizeof(cMa) - 1] = '\0';

    DS_LopTC &dsLTC = AppData::instance().dsLTC;
    int soLTC = DemLopTCByMAMH(dsLTC, cMa);
    if (soLTC > 0) {
        QMessageBox::critical(this, "Ràng buộc toàn vẹn",
            QString("Không thể xóa môn học '%1'!\nMôn học này đang được mở bởi %2 lớp tín chỉ.\n"
                    "Vui lòng hủy hoặc xóa các lớp tín chỉ liên quan trước.").arg(maHienTai).arg(soLTC));
        return;
    }

    auto ret = QMessageBox::question(this, "Xác nhận xóa",
        QString("Bạn có chắc chắn muốn xóa môn học sau khỏi hệ thống không?\n\nMã MH: %1\nTên MH: %2")
            .arg(maHienTai).arg(tenHienTai),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);

    if (ret == QMessageBox::Yes) {
        DS_MonHoc &dsMH = AppData::instance().dsMH;
        TreeMonHoc pDel = TimMonHoc(dsMH.root, cMa);
        MonHoc mhOld;
        if (pDel) mhOld = pDel->mh;

        if (XoaMonHocNoiB(dsMH.root, cMa, dsMH.n)) {
            UndoAction act;
            act.type = ACTION_XOA_MON_HOC;
            snprintf(act.description, sizeof(act.description), "Xóa môn học '%s'", cMa);
            act.mhOldData = mhOld;
            UndoRedoManager::instance().recordAction(act);

            AppData::instance().save();
            loadData();
            Toast::showSuccess(this, QString("Đã xóa môn học '%1'! (Tự động lưu)").arg(maHienTai));
        } else {
            QMessageBox::warning(this, "Lỗi", "Không tìm thấy môn học để xóa!");
        }
    }
}
