#include <iostream>
#include <iomanip>

using namespace std;

void tampilkanSaldo(double saldo){
    cout << "Saldo anda adalah : Rp." <<setprecision(3) << fixed << saldo << "\n";
}

double deposit(){
    double jumlah = 0;
    
    cout << "Masukkan jumlah deposit: Rp.";
    cin >> jumlah;

    if(jumlah <= 0){
        cout << "Masukkan jumlah yang valid\n";
        return 0;
    }else{
        return jumlah;
    }
}

double withDraw(double saldo){
    double jumlahwd = 0;

    cout << "Masukkan jumlah withdraw: Rp.";
    cin >> jumlahwd;

    if (jumlahwd > saldo){
        cout << "Saldo anda tidak mencukupi jumlah withdraw\n";
        return 0;
    }else if(jumlahwd <= 0){
        cout << "Masukkan jumlah yang valid!!\n";
    }
    else{
        return jumlahwd;
    }
    
}

int main (){
    double saldo = 0;
    int choice;

    do{
        cout << "=====================\n";
            cout << "1. Tampilkan saldo\n";
                cout << "2. Deposit\n";
            cout << "3. Withdraw\n";
        cout << "4. Keluar\n";
            cin >> choice;

        switch(choice){
            case 1: tampilkanSaldo(saldo);
                        break;
                case 2: saldo += deposit();
                        tampilkanSaldo(saldo);
                        break;
                    case 3: saldo -= withDraw(saldo);
                            tampilkanSaldo(saldo);
                            break;
                case 4: cout << "Makasih telah berkunjung!!\n";
                            break;
            default:
                cout << "Mohon masukkan pilihan yang tersedia...\n";
                    break;
        }

        cout << "==================\n\n";
    }while(choice != 4); 

    return 0;
}

