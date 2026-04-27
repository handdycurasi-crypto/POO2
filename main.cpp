#include <iostream>
#include <vector>
#include <string>
#include <windows.h>

using namespace std;

class Empleado{
protected:
    int codigo;
    string nombre;
    float salarioBase;
public:
    Empleado(int code, string name, float salaryBase) : codigo(code), nombre(name), salarioBase(salaryBase){
    }
    virtual ~Empleado(){}
    virtual float calcularSalario() = 0;
    virtual void mostrarDatos(){
        cout << "Codigo: " << codigo << endl;
        cout << "Nombre: " << nombre << endl;
        cout << "Salario Base: " << salarioBase<< endl;
    }
    int getCodigo(){
        return codigo;
    }
};

class Gerente : public Empleado{
private:
    float bono;
public:
    Gerente(int code1, string name1, float salaryBase1, float bond) : Empleado(code1, name1, salaryBase1){
        bono = bond;
    }
    float calcularSalario() override{
        return salarioBase + bono;
    }
    void mostrarDatos() override{
        cout << "------GERENTE------" << endl;
        Empleado::mostrarDatos();
        cout << "Bono: " << bono << endl;
        cout << "Salario total: " << calcularSalario()<<endl;
    }
};

class Obrero : public Empleado{
private:
    float horasExtras;
    float pagoPorHoraExtra;
public:
    Obrero(int code1, string name1, float salaryBase1, float horasExtras1, float pagoPorHoraExtra1) : Empleado(code1, name1, salaryBase1){
        horasExtras = horasExtras1;
        pagoPorHoraExtra = pagoPorHoraExtra1;
    }
    float calcularSalario() override{
        return salarioBase + (horasExtras * pagoPorHoraExtra);
    }
    void mostrarDatos() override{
        cout << "------OBRERO------" << endl;
        Empleado::mostrarDatos();
        cout << "Horas Extras: " << horasExtras << endl;
        cout << "Pago Por Horas Extra: " << pagoPorHoraExtra << endl;
        cout << "Salario Total: " << calcularSalario() << endl;
    }
};

int main(){
    vector<Empleado*> empleados;
    int opcion = 0;

    MessageBoxA(NULL, "Bienvenido al sistema de empleados", "Sistema", MB_OK | MB_ICONINFORMATION);

    do{
        cout<< "=========MENU=========" <<endl;
        cout << "1. Registrar gerente" << endl;
        cout << "2. Registrar obrero" << endl;
        cout << "3. Mostrar empleados" << endl;
        cout << "4. Buscar empleado por codigo" << endl;
        cout << "5. Eliminar empleado por codigo" << endl;
        cout << "6. salir" << endl;
        cin >> opcion;

        switch(opcion){
        case 1: {
            int code;
            string name;
            float salaryBase;
            float bond;
            cout << "------Registrar gerente-------" << endl;
            cout << "Codigo: "; cin >> code;
            cin.ignore();
            cout << "Nombre: "; getline(cin, name);
            cout << "Salario Base: "; cin >> salaryBase;
            cout << "Bono: "; cin >> bond;
            empleados.push_back(new Gerente(code, name, salaryBase, bond));
            cout << "Gerente registrado correctamente" << endl;
            MessageBoxA(NULL, "Gerente registrado correctamente", "Registro", MB_OK | MB_ICONINFORMATION);
            break; }
        case 2:{
            int code;
            string name;
            float salaryBase;
            float horasExtra1;
            float pagoPorHorasExtra1;
            cout << "------Registrar Obrero-------" << endl;
            cout << "Codigo: "; cin >> code;
            cin.ignore();
            cout << "Nombre: "; getline(cin, name);
            cout << "Salario Base: "; cin >> salaryBase;
            cout << "Horas Extra: "; cin >> horasExtra1;
            cout << "Pago por horas Extra: "; cin >> pagoPorHorasExtra1;
            empleados.push_back(new Obrero(code, name, salaryBase, horasExtra1, pagoPorHorasExtra1));
            cout << "Obrero registrado correctamente" << endl;
            MessageBoxA(NULL, "Obrero registrado correctamente", "Registro", MB_OK | MB_ICONINFORMATION);
            break;}
        case 3:
            for(Empleado* i : empleados){
                i->mostrarDatos();
            }
            MessageBoxA(NULL, "Se mostraron los empleados en consola", "Mostrar empleados", MB_OK | MB_ICONINFORMATION);
            break;
        case 4:{
            int code1;
            bool existe = false;
            cout << "Ingrese el codigo a buscar: ";
            cin >> code1;
            for(Empleado* i : empleados){
                if(code1 == i->getCodigo()){
                    i->mostrarDatos();
                    existe = true;
                }
            }
            if(existe == false){
                    cout << "Empleado no encontrado" << endl;
                    MessageBoxA(NULL, "Empleado no encontrado", "Busqueda", MB_OK | MB_ICONWARNING);
                }else{
                    MessageBoxA(NULL, "Empleado encontrado. Revise la consola.", "Busqueda", MB_OK | MB_ICONINFORMATION);
                }
            break;}
        case 5:{
            int code1;
            bool existe = false;

            cout << "Ingrese el codigo a eliminar: ";
            cin >> code1;

            for(int i = 0; i < empleados.size(); i++){
                if(empleados[i]->getCodigo() == code1){
                    delete empleados[i];
                    empleados.erase(empleados.begin() + i);
                    cout << "Empleado eliminado correctamente" << endl;
                    MessageBoxA(NULL, "Empleado eliminado correctamente", "Eliminar", MB_OK | MB_ICONINFORMATION);
                    existe = true;
                    break;
                }
            }
            if(existe == false){
                cout << "Empleado no encontrado" << endl;
                MessageBoxA(NULL, "Empleado no encontrado", "Eliminar", MB_OK | MB_ICONWARNING);
            }
            break;}
        case 6:
            cout << "Saliste del programa" << endl;
            MessageBoxA(NULL, "Saliste del programa", "Salir", MB_OK | MB_ICONINFORMATION);
            break;
        default:
            cout << "Opcion Invalida" <<endl;
            MessageBoxA(NULL, "Opcion invalida", "Error", MB_OK | MB_ICONERROR);
        }

    }while(opcion !=6);

    for(Empleado* i : empleados){
        delete i;
    }
    return 0;
}
