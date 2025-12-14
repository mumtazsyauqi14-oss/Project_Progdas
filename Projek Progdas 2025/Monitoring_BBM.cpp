#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

struct TripData {
    int id;
    string driverName;
    string vehicleType;

    double fuelStart;
    double fuelEnd;
    double fuelUsed;

    string departure;
    string destination;

    double distance;               // Jarak antar kota (km)
    double fuelConsumption;        // Konsumsi kendaraan (km per liter)
};

vector<TripData> database;


// LOAD DATA DARI input.txt
void loadData() {
    ifstream file("input.txt");
    if (!file.is_open()) {
        cout << "input.txt tidak ditemukan, membuat data baru...\n";
        return;
    }

    TripData temp;
    while (file >> temp.id >> temp.driverName >> temp.vehicleType
           >> temp.fuelStart >> temp.fuelEnd
           >> temp.departure >> temp.destination
           >> temp.distance >> temp.fuelConsumption)
    {
        temp.fuelUsed = temp.fuelStart - temp.fuelEnd;
        database.push_back(temp);
    }

    cout << "Data berhasil dimuat dari input.txt\n";
    file.close();
}


// Save data ke output.txt
void saveData() {
    ofstream file("output.txt");
    for (auto &d : database) {
        file << d.id << " " << d.driverName << " " << d.vehicleType << " "
             << d.fuelStart << " " << d.fuelEnd << " "
             << d.departure << " " << d.destination << " "
             << d.distance << " " << d.fuelConsumption << "\n";
    }
    file.close();
    cout << "Data berhasil disimpan ke output.txt!\n";
}


// Tambah data
void addData() {
    TripData d;
    cout << "\nMasukkan ID perjalanan: ";
    cin >> d.id;
    cout << "Nama supir: ";
    cin >> d.driverName;
    cout << "Jenis kendaraan (Truk/Bus): ";
    cin >> d.vehicleType;
    cout << "BBM awal (liter): ";
    cin >> d.fuelStart;
    cout << "BBM akhir (liter): ";
    cin >> d.fuelEnd;
    cout << "Kota asal: ";
    cin >> d.departure;
    cout << "Kota tujuan: ";
    cin >> d.destination;
    cout << "Jarak antar kota (km): ";
    cin >> d.distance;
    cout << "Konsumsi kendaraan (km/liter): ";
    cin >> d.fuelConsumption;

    d.fuelUsed = d.fuelStart - d.fuelEnd;

    database.push_back(d);
    saveData();

    cout << "Data berhasil ditambahkan!\n";
}

// Deteksi supir mengambil bahan bakar

void detectFuelTheft(const TripData &d) {
    double expectedFuelUsed = d.distance / d.fuelConsumption;
    double tolerance = 5.0;

    cout << "    BBM seharusnya terpakai : " << expectedFuelUsed << " liter\n";
    cout << "    BBM aktual terpakai     : " << d.fuelUsed << " liter\n";

    if (d.fuelUsed > expectedFuelUsed + tolerance) {
        cout << " PERINGATAN! PENGGUNAAN BBM TIDAK STANDAR.\n";
    } else {
        cout << " AMAN, penggunan BBM standar.\n";
    }
}


// Tampilkan seluruh data

void showData() {
    cout << "\nDATA PERJALANAN\n";
    for (auto &d : database) {
        cout     << "\nID       : " << d.id << "\n";
        cout     << " Supir     : " << d.driverName << "\n";
        cout     << " Kendaraan : " << d.vehicleType << "\n";
        cout     << " BBM Awal  : " << d.fuelStart << "\n";
        cout     << " BBM Akhir : " << d.fuelEnd << "\n";
        cout     << " Dipakai   : " << d.fuelUsed << "\n";
        cout     << " Rute      : " << d.departure << " -> " << d.destination << "\n";
        cout     << " Jarak     : " << d.distance << " km" << "\n";
        cout     << " Konsumsi  : " << d.fuelConsumption << " km/l\n";

        detectFuelTheft(d);
    }
    cout << "__________________________________________\n";
}


// Edit data

void editData() {
    int id;
    cout << "\nMasukkan ID yang ingin diedit: ";
    cin >> id;

    for (auto &d : database) {
        if (d.id == id) {
            cout << "Masukkan BBM akhir yang baru: ";
            cin >> d.fuelEnd;
            d.fuelUsed = d.fuelStart - d.fuelEnd;
            saveData();
            cout << "Data berhasil diedit!\n";
            return;
        }
    }

    cout << "ID tidak ditemukan!\n";
}


// transaksi penggunaan BBM tambahan

void transactionFuel() {
    int id;
    cout << "\nMasukkan ID perjalanan: ";
    cin >> id;

    for (auto &d : database) {
        if (d.id == id) {
            double extra;
            cout << "Masukkan BBM tambahan yang digunakan (liter): ";
            cin >> extra;
            d.fuelEnd -= extra;
            d.fuelUsed = d.fuelStart - d.fuelEnd;
            saveData();
            cout << "Transaksi berhasil dicatat!\n";
            return;
        }
    }

    cout << "ID tidak ditemukan!\n";
}


// Hapus data
void deleteData() {
    int id;
    cout << "Masukkan ID yang ingin dihapus: ";
    cin >> id;

    for (auto it = database.begin(); it != database.end(); ++it) {
        if (it->id == id) {
            database.erase(it);
            saveData();
            cout << "Data berhasil dihapus!\n";
            return;
        }
    }
    cout << "ID tidak ditemukan!\n";
}




// Tampilkan data berdasarkan ID
void showSingleData() {
    int id;
    cout << "Masukkan ID perjalanan yang ingin ditampilkan: ";
    cin >> id;

    for (auto &d : database) {
        if (d.id == id) {
            cout << "\n DATA PERJALANAN ID " << d.id <<"\n";
            cout << "Supir       : " << d.driverName << "\n";
            cout << "Kendaraan   : " << d.vehicleType << "\n";
            cout << "BBM Awal    : " << d.fuelStart << " liter\n";
            cout << "BBM Akhir   : " << d.fuelEnd << " liter\n";
            cout << "Dipakai     : " << d.fuelUsed << " liter\n";
            cout << "Rute        : " << d.departure << " -> " << d.destination << "\n";
            cout << "Jarak       : " << d.distance << " km\n";
            cout << "Konsumsi    : " << d.fuelConsumption << " km/liter\n\n";

            //deteksi pencurian
            detectFuelTheft(d);

            cout << "__________________________________________\n";
            return;
        }
    }

    cout << "ID tidak ditemukan!\n";
}





// Menu
int main() {
    loadData();

    int choice;
    do {
        cout << "\n SISTEM MONITORING BBM TRUK/BUS \n";
        cout << "1. Tambah Data\n";
        cout << "2. Edit Data\n";
        cout << "3. Tampilkan Data Berdasarkan ID\n";
        cout << "4. Tampilkan Semua Data\n";
        cout << "5. Transaksi BBM (Pemakaian tambahan)\n";
        cout << "6. Hapus Data\n";
        cout << "7. Keluar\n";
        cout << "Pilih menu: ";
        cin >> choice;

        switch (choice) {
            case 1: addData(); break;
            case 2: editData(); break;
            case 3: showSingleData(); break;
            case 4: showData(); break;
            case 5: transactionFuel(); break;
            case 6: deleteData(); break;
            case 7: cout << "Keluar...\n"; break;
            default: cout << "Pilihan tidak valid!\n";
        }

    } while (choice != 7);

    return 0;
}
