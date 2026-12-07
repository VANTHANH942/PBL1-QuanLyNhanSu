#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int SO_TUAN= 4;
const int SO_NGAY= 6;

class Nhanvien{
protected:
	string maNV;
	string hoten;
	string ngaysinh;
	string phongban;
	double luongcoban;
	int chamcong[SO_TUAN][SO_NGAY];
public:
	Nhanvien(string ma= "", string ten= "", string ns= "", string pb= "", double lcb= 0){
		maNV = ma;
        hoten = ten;
        ngaysinh = ns;
        phongban = pb;
        luongcoban = lcb;
        for (int i=0; i<SO_TUAN ; i++){
        	for (int j=0; j<SO_NGAY ; j++){
        		chamcong[i][j]= 8;
			}
		}
	}
	virtual ~Nhanvien(){}
	string getMaNV(){return maNV;}
	string getHoTen(){return hoten;}
	string getPhongBan(){return phongban;}
    double getLuongCoBan(){return luongcoban;}
    void setHoTen(string ten){ hoten=ten;}
    void setNgaySinh(string ns){ ngaysinh=ns;}
    void setPhongBan(string pb){ phongban=pb;}
    void setLuongCoBan(double lcb){ luongcoban=lcb;}
    
    bool capnhatcong(int tuan, int thu, int gio){
        if (tuan>=1 && tuan<=SO_TUAN && thu>=2 && thu<=7 && gio>=0 && gio<=12){
        	chamcong[tuan-1][thu-2]=gio;
        	return true;
        }
        return false;
    }
    int tonggiocong(){
        int tong = 0;
        for (int i = 0; i < SO_TUAN; i++){
            for (int j = 0; j < SO_NGAY; j++){
                tong += chamcong[i][j];
            }
        }
        return tong;
    }
    void xembangcong(){
        cout << "Bang cham cong cua " << hoten << "(" << maNV << "):\n";
        cout << "Tuan | T2  T3  T4  T5  T6  T7 | Tong\n";
        cout<<string(36, '-')<<"\n";
        for (int i=0; i<SO_TUAN; i++){
            int tongtuan = 0;
            cout<< "  " << i + 1 << "  | ";
            for (int j = 0; j < SO_NGAY; j++){
                cout<< setw(2) << chamcong[i][j] << "  ";
                tongtuan += chamcong[i][j];
            }
            cout<<" |"<<setw(3) << tongtuan << "h\n";
        }
        cout<< "Tong gio cong: " << tonggiocong() << "h/192h\n";
    }
    
    virtual double tinhluong(){
        return luongcoban;
    }
    double luongthucte(){
        return tinhluong()*(tonggiocong()/192.0);
    }
    virtual void nhap(){
        cout<< "Ho ten:";
        getline(cin, hoten);
        cout<< "Ngay sinh (dd/mm/yyyy):";
        getline(cin, ngaysinh);
        cout<< "Phong ban:";
        getline(cin, phongban);
        cout<< "Luong co ban:";
        cin>> luongcoban;
        cin.ignore();
    }
    virtual void xuat(){
        cout <<left << setw(8) << maNV
             <<setw(30) << hoten
             <<setw(12) << ngaysinh
             <<setw(15) << phongban
             <<right << setw(5) << tonggiocong() <<"h "
             <<setw(12) << fixed << setprecision(0) << luongthucte()<<"\n";
    }
};
class Quanlynhansu{
private:
	Nhanvien** ds;
	int n;
	int succhua;
	void morongmang(){
		if (n<succhua) return;
		int moi;
		if(succhua==0){
			moi=10;
		}else{
			moi= succhua*2;
		}
		Nhanvien** temp=new Nhanvien*[moi];
		for(int i=0 ; i<n; i++){
			temp[i]=ds[i];
		}
		delete[] ds;
		ds=temp;
		succhua=moi;
	}
public:
	Quanlynhansu(){
		ds=nullptr;
		n=0;
		succhua=0;
	}
	~Quanlynhansu(){
		for (int i=0; i<n ; i++){
			delete ds[i];
		}
		delete[] ds;
	}
	
	void themvaomang(Nhanvien* nv){
		morongmang();
		ds[n] = nv;
		n++;
	}
	int timvitri(string ma){
		for(int i=0 ; i<n ; i++){
			if(ds[i]->getMaNV() == ma) return i;
		}
		return -1;
	}
	void dulieumau(){
		themvaomang(new Nhanvien("001", "Tran Van Thanh", "12/03/2004", "Data", 20000000));
		themvaomang(new Nhanvien("002", "Nguyen Van Tam", "26/06/2005", "Backend", 18000000));
		themvaomang(new Nhanvien("003", "Pham Dao Thien", "18/09/2002", "AI", 24000000));
	}
	void intieude(){
		cout<<left << setw(8) << "Ma NV"
            <<setw(30) << "Ho ten"
            <<setw(12) << "Ngay sinh"
            <<setw(15) << "Phong ban"
            <<right << setw(7) << "Gio cong"
            <<setw(12) << "Luong"<<"\n";	
        cout<<string(86, '-')<<"\n";
	}
	void hienthi(){
		if (n==0){
			cout<<"Danh sach trong\n";
			return;
		}
		cout<<"\nDanh sach nhan vien\n";
		intieude();
		for(int i=0 ; i<n ; i++){
			ds[i]->xuat();
		}
	}
	void themNV(){
		cout<<"\nThem nhan vien\n";
		string ma;
		cout<<"Ma NV:";
		getline(cin, ma);
		if(timvitri(ma) != -1){
			cout<<"Ma nhan vien da ton tai\n";
			return;
		}
		Nhanvien*nv=new Nhanvien(ma);
		nv->nhap();
		themvaomang(nv);
		cout<<"Them thanh cong\n";
	}
	void suaTTNV(){
		cout<<"\nSua thong tin\n";
		string ma;
		cout<<"Nhap ma nhan vien can sua:";
		getline(cin, ma);
		int vt=timvitri(ma);
		if (vt==-1){
			cout<<"Khong tim thay ma "<<ma<<"\n";
			return;
		}
		cout<<"Sua thong tin nhan vien:"<< ds[vt]->getHoTen()<<"\n";
		ds[vt]->nhap();
		cout<<"Cap nhat thanh cong\n";
	}
	void xoaNV(){
		cout<<"\nXoa nhan vien\n";
		string ma;
		cout<<"Nhap ma nhan vien can xoa:";
		getline(cin,ma);
		int vt=timvitri(ma);
		if (vt==-1){
			cout<<"Khong tim thay ma "<<ma<<"\n";
			return;
		}
		delete ds[vt];
		for(int i=vt ; i<n-1; i++){
			ds[i]=ds[i+1];
		}
		n--;
		cout<<"Da xoa nhan vien "<<ma<<"\n";
	}
	void timkiem(){
		cout<<"\nTim kiem nhan vien\n";
		string key;
		cout<<"Nhap ma hoac ten can tim:";
		getline(cin, key);
		bool co=false;
		intieude();
		for(int i=0 ; i<n ; i++){
			if (ds[i]->getMaNV().find(key) != string::npos || ds[i]->getHoTen().find(key) != string::npos){
				ds[i]->xuat();
				co=true;
			}
		}
		if(!co){
			cout<<"Khong tim thay\n";
		}
	}
	void chamcongNV(){
		cout<<"\nQuan ly cham cong\n";
		string ma;
		cout<<"Nhap ma nhan vien:\n";
		getline(cin, ma);
		int vt=timvitri(ma);
		if(vt==-1){
			cout<<"Khong tim thay nhan vien\n";
			return;
		}
		ds[vt]->xembangcong();
		cout<<"Sua gio cong?(1:co, 0:khong): ";
		int chon;
		cin>>chon;
		if(chon==1){
			int tuan, thu, gio;
			cout<<"Tuan(1-4):";
			cin>>tuan;
			cout<<"Thu(2-7):";
			cin>>thu;
			cout<<"So gio(0-12):";
			cin>>gio;
			if(ds[vt]->capnhatcong(tuan, thu, gio)){
				cout<<"Cap nhat thanh cong\n";
				ds[vt]->xembangcong();
			}else{
				cout<<"Du lieu khong hop le\n";
			}
		}
		cin.ignore();
	}
};
void inMENU(){
	cout<<"\nQuan ly nhan su\n";
	cout<<"1.Hien thi danh sach\n";
    cout<<"2.Them nhan vien\n";
    cout<<"3.Sua thong tin nhan vien\n";
    cout<<"4.Xoa nhan vien\n";
    cout<<"5.Tim kiem nhan vien\n";
    cout<<"6.Xem/Sua bang cham cong\n";
    cout<<"0.Thoat\n";
    cout<<string(32, '-')<<"\n";
    cout<<"Chon chuc nang:";
}
int main(){
	Quanlynhansu ql;
	ql.dulieumau();
	int chon;
	do{
		inMENU();
		if(!(cin>>chon)){
			cin.clear();
			cin.ignore(1000, '\n');
			cout<<"Vui long nhap so\n";
			chon=-1;
			continue;
		}
		cin.ignore();
		switch(chon){
			case 1: ql.hienthi(); break;
			case 2: ql.themNV(); break;
			case 3: ql.suaTTNV(); break;
			case 4: ql.xoaNV(); break;
			case 5: ql.timkiem(); break;
			case 6: ql.chamcongNV(); break;
			case 0: cout<<"Thoat\n"; break;
			default: cout<<"Khong hop le\n"; 
		}
	}while (chon!=0);
	return 0;
}



