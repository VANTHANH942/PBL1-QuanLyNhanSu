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
    
    virtual string getchucvu()=0;
    virtual double tinhluong()=0;
    virtual string getchitiet()=0;
    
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
             <<setw(12) << getchucvu()
             <<setw(15) << phongban
             <<right << setw(5) << tonggiocong() <<"h "
             <<setw(12) << fixed << setprecision(0) << luongthucte()<<" "
             <<left << getchitiet() << "\n";
    }
};
class Developer : public Nhanvien{
private:
	string kynang[3];
	int OT;
	double giaOT;
public:
	Developer(string ma="", string ten="", string ns="", string pb="", double lcb=0, string kn1="C++", string kn2="Java", string kn3="Python", int ot=0, double giaot=150000) : Nhanvien(ma, ten, ns, pb, lcb){
		kynang[0]=kn1;
		kynang[1]=kn2;
		kynang[2]=kn3;
		OT=ot;
		giaOT=giaot;	
	}
	string getchucvu() override{return "Developer";}
	double tinhluong() override{
		return luongcoban+OT*giaOT;
	}
	string getchitiet() override{
		return kynang[0]+"/"+kynang[1]+"/"+kynang[2]+" | OT:"+ to_string(OT)+"h";
	}
	void nhap() override{
        Nhanvien::nhap();
        cout << "Nhap 3 ky nang chinh:\n";
        for(int i = 0; i < 3; i++){
            cout<< "  Ky nang "<< i+1 <<": ";
            getline(cin, kynang[i]);
        }
        cout<< "So gio OT: ";
        cin>> OT;
        cout<< "Don gia OT: ";
        cin>> giaOT;
        cin.ignore();
    }
};
class Tester : public Nhanvien{
private:
    int sobug;
    double thuongbug;
    string loaitest;
public:
    Tester(string ma="", string ten="", string ns="", string pb="", double lcb=0, int bug=0, double thuong=50000, string loai="Automation") : Nhanvien(ma, ten, ns, pb, lcb){
        sobug=bug;
        thuongbug=thuong;
        loaitest=loai;
    }
    string getchucvu() override{return "Tester";}
    double tinhluong() override{
        return luongcoban+sobug*thuongbug;
    }
    string getchitiet() override{
        return loaitest+" | Bug:"+to_string(sobug);
    }
    void nhap() override{
        Nhanvien::nhap();
        cout<< "Loai kiem thu (Manual/Automation): ";
        getline(cin, loaitest);
        cout<< "So bug phat hien: ";
        cin>> sobug;
        cout<< "Thuong moi bug: ";
        cin>> thuongbug;
        cin.ignore();
    }
};
class QuanLyDuAn : public Nhanvien{
private:
    int soduan;
    double phucap;
    double hesokpi;
public:
    QuanLyDuAn(string ma="", string ten="", string ns="", string pb="", double lcb=0, int da=1, double pc=3000000, double kpi=1.0) : Nhanvien(ma, ten, ns, pb, lcb){
        soduan=da;
        phucap=pc;
        hesokpi=kpi;
    }
    string getchucvu() override{return "ProjectMgr";}
    double tinhluong() override{
        return luongcoban*hesokpi+soduan*phucap;
    }
    string getchitiet() override{
        string sKpi=to_string(hesokpi).substr(0, 4);
        return "DA:"+to_string(soduan)+" | KPI:"+sKpi;
    }
    void nhap() override {
        Nhanvien::nhap();
        cout<<"So du an dang quan ly: ";
        cin>>soduan;
        cout<<"Phu cap moi du an: ";
        cin>>phucap;
        cout<<"He so KPI(VD:1.0, 1.2): ";
        cin>>hesokpi;
        cin.ignore();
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
		themvaomang(new Developer("001", "Tran Thuan Phan", "12/03/2004", "Data", 20000000, "C++", "Python", "SQL", 10, 150000));
		themvaomang(new Tester("002", "Nguyen Van Tam", "26/06/2005", "Backend", 18000000, 20, 50000, "Automation"));
		themvaomang(new QuanLyDuAn("003", "Pham Dao Thien", "18/09/2002", "AI", 24000000, 2, 3000000, 1.15));
	}
	void intieude(){
		cout<<left << setw(8) << "Ma NV"
            <<setw(30) << "Ho ten"
            <<setw(12) << "Ngay sinh"
            <<setw(12) << "Chuc vu"
            <<setw(15) << "Phong ban"
            <<right << setw(7) << "Gio cong"
            <<setw(12) << "Luong"<<" "
			<<left << "Chi tiet\n";	
        cout<<string(116, '-')<<"\n";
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
		cout<<"1. Developer\n";
        cout<<"2. Tester\n";
        cout<<"3. Quan ly du an\n";
        cout<<"Chon loai (1-3): ";
        int loai;
        cin>>loai;
        cin.ignore();
        if(loai<1 || loai>3){
            cout<<"Lua chon khong hop le\n";
            return;
        }
		string ma;
		cout<<"Ma NV:";
		getline(cin, ma);
		if(timvitri(ma) != -1){
			cout<<"Ma nhan vien da ton tai\n";
			return;
		}
		Nhanvien*nv=nullptr;
		if(loai==1) nv=new Developer(ma);
		else if(loai==2) nv=new Tester(ma);
		else nv=new QuanLyDuAn(ma);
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
	void sapxepvathongke(){
		if (n==0){
			cout<<"Danh sach trong\n";
			return;
		}
		for(int i=0 ; i<n-1 ; i++){
			for(int j=i+1 ; j<n ; j++){
				if(ds[i]->luongthucte() < ds[j]->luongthucte()){
					Nhanvien* temp= ds[i];
					ds[i]=ds[j];
					ds[j]=temp;
				}
			}
		}
		cout<<"\nDanh sach sau khi sap xep luong giam dan:\n";
		hienthi();
		double tongluong=0;
		int demDev=0, demTest=0, demPM=0;
        for (int i=0; i<n; i++){
            tongluong+=ds[i]->luongthucte();
            string cv=ds[i]->getchucvu();
            if (cv=="Developer") demDev++;
            else if (cv=="Tester") demTest++;
            else demPM++;
        }
        cout<<"\n THONG KE QUY LUONG \n";
        cout<<"Tong nhan su  : "<< n <<" (Dev: "<< demDev <<", Tester: "<< demTest <<", PM: "<< demPM <<")\n";
        cout<<"Tong quy luong: "<< fixed << setprecision(0) << tongluong <<" VND\n";
        cout<<"Luong TB      : "<< fixed << setprecision(0) << tongluong/n <<" VND\n";
        cout<<"Luong cao nhat: "<< ds[0]->getHoTen() <<" ("<< ds[0]->getchucvu() <<") - "<< fixed << setprecision(0) << ds[0]->luongthucte() <<" VND\n";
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
    cout<<"7.Sap xep va thong ke luong\n";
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
			case 7: ql.sapxepvathongke(); break;
			case 0: cout<<"Thoat\n"; break;
			default: cout<<"Khong hop le\n"; 
		}
	}while (chon!=0);
	return 0;
}


