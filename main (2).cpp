#include <iostream>
#include <string>
#include <fstream>
using namespace std;

// Clase principal de los usuarios del banco
class Usuario {
private:
    string usuario, clave, nombre;
    bool activo;
public:
    Usuario() { usuario = ""; clave = ""; nombre = ""; activo = true; }
    Usuario(string u, string c, string n) {
        usuario = u; clave = c; nombre = n; activo = true;
    }
    string getUsuario() { return usuario; }
    string getClave() { return clave; }
    string getNombre() { return nombre; }
    bool getActivo() { return activo; }
    void desactivar() { activo = false; }
};

class Administrador : public Usuario {
public:
    Administrador() : Usuario("admin", "admin123", "Administrador") { }
};

class Trabajador : public Usuario {
private:
    string cargo;
public:
    Trabajador() { cargo = ""; }
    Trabajador(string u, string c, string n, string ca) : Usuario(u, c, n) { cargo = ca; }
    string getCargo() { return cargo; }
};

// Tarjeta que pertenece a cada cliente
class TarjetaDebito {
private:
    bool bloqueada, bloqueoDefinitivoEstado, comprasInternacionales, comprasInternet, contactless;
    int codigoOTP;
    string pin;
    double topeRetiros, topeCompras, topeTransferencias;
    int maxRetiros, maxCompras, maxTransferencias;
    string fechaUso;
    double comprasHoy, transferenciasHoy, retirosHoy;
    int cantidadComprasHoy, cantidadTransferenciasHoy, cantidadRetirosHoy;
    void revisarFecha(string fecha) {
        if (fechaUso != fecha) {
            fechaUso = fecha;
            comprasHoy = 0;
            transferenciasHoy = 0;
            retirosHoy = 0;
            cantidadComprasHoy = 0;
            cantidadTransferenciasHoy = 0;
            cantidadRetirosHoy = 0;
        }
    }
public:
    TarjetaDebito() {
        bloqueada = false; bloqueoDefinitivoEstado = false; codigoOTP = 583921;
        comprasInternacionales = false;
        comprasInternet = true; contactless = true; pin = "1234";
        topeRetiros = 500000; topeCompras = 500000; topeTransferencias = 1000000;
        maxRetiros = 5; maxCompras = 10; maxTransferencias = 5;
        fechaUso = ""; comprasHoy = 0; transferenciasHoy = 0; retirosHoy = 0;
        cantidadComprasHoy = 0; cantidadTransferenciasHoy = 0; cantidadRetirosHoy = 0;
    }
    bool puedeRetirar(double valor) {
        if (bloqueada || valor <= 0) return false;
        return valor <= topeRetiros && cantidadRetirosHoy < maxRetiros
               && retirosHoy + valor <= topeRetiros;
    }
    void registrarRetiro(double valor) {
        retirosHoy += valor;
        cantidadRetirosHoy++;
    }
    bool puedeComprar(double valor) {
        if (bloqueada || !comprasInternet || valor <= 0) return false;
        return valor <= topeCompras && cantidadComprasHoy < maxCompras
               && comprasHoy + valor <= topeCompras;
    }
    void registrarCompra(double valor) {
        comprasHoy += valor;
        cantidadComprasHoy++;
    }
    bool puedeTransferir(double valor) {
        if (bloqueada || valor <= 0) return false;
        return valor <= topeTransferencias && cantidadTransferenciasHoy < maxTransferencias
               && transferenciasHoy + valor <= topeTransferencias;
    }
    void registrarTransferencia(double valor) {
        transferenciasHoy += valor;
        cantidadTransferenciasHoy++;
    }
    void prepararOperaciones(string fecha) {
        if (fecha.length() >= 10) revisarFecha(fecha.substr(0, 10));
        else revisarFecha(fecha);
    }
    void cambiarBloqueo() {
        if (bloqueoDefinitivoEstado) {
            cout << "La tarjeta tiene bloqueo definitivo. Solicite reposicion.\n";
        } else {
            bloqueada = !bloqueada;
            if (bloqueada) cout << "Tarjeta bloqueada.\n";
            else cout << "Tarjeta desbloqueada.\n";
        }
    }
    void bloqueoDefinitivo() {
        bloqueada = true;
        bloqueoDefinitivoEstado = true;
        cout << "Tarjeta bloqueada definitivamente. Solicitud de reposicion registrada.\n";
    }
    void cambiarPin() {
        string nuevo;
        cout << "Nuevo PIN de 4 digitos: "; cin >> nuevo;
        bool correcto = (nuevo.length() == 4);
        for (int i = 0; i < (int)nuevo.length(); i++) {
            if (nuevo[i] < '0' || nuevo[i] > '9') correcto = false;
        }
        if (correcto) { pin = nuevo; cout << "PIN actualizado.\n"; }
        else cout << "El PIN debe tener exactamente 4 numeros.\n";
    }
    void configuracion() {
        int op;
        do {
            cout << "\n--- CONFIGURACION DE TARJETA ---\n1. Compras internacionales\n2. Compras por internet\n3. Contactless\n4. Cambiar topes\n5. Ver estado\n0. Volver\nOpcion: "; cin >> op;
            if (op == 1) { comprasInternacionales = !comprasInternacionales; cout << "Configuracion actualizada.\n"; }
            else if (op == 2) { comprasInternet = !comprasInternet; cout << "Configuracion actualizada.\n"; }
            else if (op == 3) { contactless = !contactless; cout << "Configuracion actualizada.\n"; }
            else if (op == 4) {
                cout << "Tope diario retiros: "; cin >> topeRetiros;
                cout << "Tope diario compras: "; cin >> topeCompras;
                cout << "Tope diario transferencias: "; cin >> topeTransferencias;
                cout << "Topes actualizados.\n";
            } else if (op == 5) {
                if (bloqueada) cout << "Estado: BLOQUEADA\n";
                else cout << "Estado: ACTIVA\n";
                if (comprasInternacionales) cout << "Internacionales: Si\n";
                else cout << "Internacionales: No\n";
                if (comprasInternet) cout << "Internet: Si\n";
                else cout << "Internet: No\n";
                if (contactless) cout << "Contactless: Si\n";
                else cout << "Contactless: No\n";
                cout << "Topes: retiros $" << topeRetiros << ", compras $" << topeCompras << ", transferencias $" << topeTransferencias << endl;
            }
        } while (op != 0);
    }
    void generarOTP() {
        if (bloqueada) cout << "No se puede generar un codigo: tarjeta bloqueada.\n";
        else {
            cout << "Codigo temporal de retiro (simulado): " << codigoOTP << endl;
            codigoOTP++;
            if (codigoOTP > 999999) codigoOTP = 100000;
        }
    }
    bool getBloqueada() { return bloqueada; }
};

class Cliente : public Usuario {
private:
    string documento, telefono;
    TarjetaDebito tarjeta; // Composicion: el cliente tiene una tarjeta
    bool alertaSMS, alertaCorreo, alertaPush;
    string dispositivos[10];
    int totalDispositivos;
public:
    Cliente() {
        documento = ""; telefono = "";
        alertaSMS = true; alertaCorreo = true; alertaPush = true;
        totalDispositivos = 0;
    }
    Cliente(string u, string c, string n, string d, string t) : Usuario(u, c, n) {
        documento = d; telefono = t;
        alertaSMS = true; alertaCorreo = true; alertaPush = true;
        totalDispositivos = 0;
    }
    string getDocumento() { return documento; }
    string getTelefono() { return telefono; }
    void cambiarEstadoTarjeta() { tarjeta.cambiarBloqueo(); }
    void bloquearTarjetaDefinitivo() { tarjeta.bloqueoDefinitivo(); }
    void cambiarPinTarjeta() { tarjeta.cambiarPin(); }
    void configurarTarjeta() { tarjeta.configuracion(); }
    void generarOTPTarjeta() { tarjeta.generarOTP(); }
    bool tarjetaPuedeComprar(double valor) { return tarjeta.puedeComprar(valor); }
    void tarjetaRegistrarCompra(double valor) { tarjeta.registrarCompra(valor); }
    bool tarjetaPuedeRetirar(double valor) { return tarjeta.puedeRetirar(valor); }
    void tarjetaRegistrarRetiro(double valor) { tarjeta.registrarRetiro(valor); }
    bool tarjetaPuedeTransferir(double valor) { return tarjeta.puedeTransferir(valor); }
    void tarjetaRegistrarTransferencia(double valor) { tarjeta.registrarTransferencia(valor); }
    void tarjetaPreparar(string fecha) { tarjeta.prepararOperaciones(fecha); }
    void configurarAlertas() {
        int op;
        do {
            cout << "\n--- ALERTAS ---\n";
            if (alertaSMS) cout << "1. SMS: ACTIVAS\n";
            else cout << "1. SMS: INACTIVAS\n";
            if (alertaCorreo) cout << "2. Correo: ACTIVAS\n";
            else cout << "2. Correo: INACTIVAS\n";
            if (alertaPush) cout << "3. Notificaciones: ACTIVAS\n";
            else cout << "3. Notificaciones: INACTIVAS\n";
            cout << "0. Volver\nOpcion: ";
            cin >> op;
            if (op == 1) alertaSMS = !alertaSMS;
            else if (op == 2) alertaCorreo = !alertaCorreo;
            else if (op == 3) alertaPush = !alertaPush;
        } while (op != 0);
    }
    void registrarDispositivo() {
        if (totalDispositivos < 10) {
            cout << "Nombre del dispositivo (una palabra): ";
            cin >> dispositivos[totalDispositivos];
            totalDispositivos++;
            cout << "Dispositivo registrado.\n";
        } else cout << "Limite de dispositivos alcanzado.\n";
    }
    void mostrarDispositivos() {
        if (totalDispositivos == 0) cout << "No hay dispositivos registrados.\n";
        for (int i = 0; i < totalDispositivos; i++)
            cout << i + 1 << ". " << dispositivos[i] << endl;
    }
    void cerrarDispositivos() {
        totalDispositivos = 0;
        cout << "Se cerraron las sesiones registradas (simulacion).\n";
    }
};

class Movimiento {
private:
    string tipo, concepto, fecha, estado, canal;
    int referencia;
    double valor;
public:
    Movimiento() {
        tipo = ""; concepto = ""; fecha = ""; estado = "APLICADA";
        canal = "CONSOLA"; referencia = 0; valor = 0;
    }
    Movimiento(string ti, string co, double va, string fe, string es) {
        tipo = ti; concepto = co; valor = va; fecha = fe; estado = es;
        canal = "CONSOLA"; referencia = 0;
    }
    void setReferencia(int r) { referencia = r; }
    void mostrar(int numero) {
        cout << numero << ". Fecha/hora: " << fecha << " | " << tipo << " | " << concepto
             << " | $" << valor << " | Estado: " << estado
             << " | Canal: " << canal << " | Referencia: " << referencia << endl;
    }
    string getTipo() { return tipo; }
    double getValor() { return valor; }
    string getConcepto() { return concepto; }
    string getFecha() { return fecha; }
    string getEstado() { return estado; }
    string getCanal() { return canal; }
    int getReferencia() { return referencia; }
};

class Bolsillo {
private:
    string nombre;
    double saldo, meta;
    bool bloqueado;
public:
    Bolsillo() { nombre = ""; saldo = 0; meta = 0; bloqueado = false; }
    Bolsillo(string n, double m) { nombre = n; saldo = 0; meta = m; bloqueado = false; }
    string getNombre() { return nombre; }
    double getSaldo() { return saldo; }
    void agregar(double v) { if (v > 0) saldo += v; }
    bool retirar(double v) {
        if (v > 0 && v <= saldo && !bloqueado) { saldo -= v; return true; }
        return false;
    }
    void cambiarBloqueo() { bloqueado = !bloqueado; }
    void mostrar() {
        cout << nombre << " | Saldo: $" << saldo << " | Meta: $" << meta << " | ";
        if (bloqueado) cout << "Bloqueado";
        else cout << "Disponible";
        cout << endl;
    }
};

class Cuenta {
private:
    int numero;
    string titular, estado, alias;
    double saldo, bloqueado;
    bool principal;
    Movimiento movimientos[200];
    int cantidadMovimientos;
    Bolsillo bolsillos[10];
    int cantidadBolsillos;
protected:
    void actualizarSaldo(double nuevoSaldo) { saldo = nuevoSaldo; }
public:
    Cuenta() {
        numero = 0; titular = ""; estado = "ACTIVA"; alias = "";
        saldo = 0; bloqueado = 0; principal = false;
        cantidadMovimientos = 0; cantidadBolsillos = 0;
    }
    Cuenta(int num, string t, string a) {
        numero = num; titular = t; estado = "ACTIVA"; alias = a;
        saldo = 0; bloqueado = 0; principal = false;
        cantidadMovimientos = 0; cantidadBolsillos = 0;
    }
    int getNumero() { return numero; }
    string getTitular() { return titular; }
    string getEstado() { return estado; }
    double getSaldo() { return saldo; }
    double getSaldoDisponible() { return saldo - bloqueado; }
    double getSaldoContable() { return saldo; }
    double getBloqueado() { return bloqueado; }
    string getAlias() { return alias; }
    bool getPrincipal() { return principal; }
    void setAlias(string a) { alias = a; }
    void setPrincipal(bool p) { principal = p; }
    bool bloquearDinero(double valor) {
        if (valor > 0 && valor <= saldo - bloqueado && estado == "ACTIVA") {
            bloqueado += valor;
            return true;
        }
        return false;
    }
    bool liberarDinero(double valor) {
        if (valor > 0 && valor <= bloqueado) {
            bloqueado -= valor;
            return true;
        }
        return false;
    }
    void cambiarBloqueo() {
        if (estado == "CERRADA") cout << "La cuenta esta cerrada y no se puede cambiar.\n";
        else if (estado == "ACTIVA") estado = "BLOQUEADA";
        else estado = "ACTIVA";
    }
    void agregarMovimiento(string tipo, string concepto, double valor, string fecha, string estadoMov) {
        if (cantidadMovimientos < 200) {
            movimientos[cantidadMovimientos] = Movimiento(tipo, concepto, valor, fecha, estadoMov);
            movimientos[cantidadMovimientos].setReferencia(cantidadMovimientos + 1);
            cantidadMovimientos++;
        }
    }
    bool depositar(double valor, string concepto, string fecha) {
        if (valor <= 0 || estado != "ACTIVA") return false;
        saldo += valor;
        agregarMovimiento("Credito", concepto, valor, fecha, "APLICADA");
        return true;
    }
    bool retirar(double valor, string concepto, string fecha) {
        if (valor <= 0 || estado != "ACTIVA" || saldo - bloqueado < valor) return false;
        saldo -= valor;
        agregarMovimiento("Debito", concepto, valor, fecha, "APLICADA");
        return true;
    }
    void mostrarDatos() {
        cout << "Cuenta: " << numero << " | Alias: ";
        if (alias == "") cout << "Sin alias";
        else cout << alias;
        cout << " | Titular: " << titular
             << " | Saldo disponible: $" << getSaldoDisponible()
             << " | Saldo contable: $" << saldo
             << " | Saldo bloqueado: $" << bloqueado
             << " | Estado: " << estado;
        if (principal) cout << " | CUENTA PRINCIPAL";
        cout << endl;
    }
    void mostrarMovimientos() {
        if (cantidadMovimientos == 0) cout << "No hay movimientos.\n";
        for (int i = 0; i < cantidadMovimientos; i++) movimientos[i].mostrar(i + 1);
    }
    void exportarMovimientos(ofstream &archivo, string mes) {
        for (int i = 0; i < cantidadMovimientos; i++) {
            if (mes == "TODOS" || movimientos[i].getFecha().find(mes) != string::npos) {
                archivo << i + 1 << " | " << movimientos[i].getFecha()
                        << " | " << movimientos[i].getTipo()
                        << " | " << movimientos[i].getConcepto()
                        << " | $" << movimientos[i].getValor()
                        << " | " << movimientos[i].getEstado()
                        << " | Canal: " << movimientos[i].getCanal()
                        << " | Referencia: " << movimientos[i].getReferencia() << endl;
            }
        }
    }
    void generarComprobante() {
        int n;
        cout << "Numero del movimiento: ";
        cin >> n;
        if (n < 1 || n > cantidadMovimientos) {
            cout << "Movimiento no encontrado.\n";
            return;
        }
        ofstream archivo("comprobante.txt");
        archivo << "COMPROBANTE DE MOVIMIENTO\n";
        archivo << "Cuenta: " << numero << endl;
        archivo << "Titular: " << titular << endl;
        archivo << "Fecha y hora: " << movimientos[n-1].getFecha() << endl;
        archivo << "Tipo: " << movimientos[n-1].getTipo() << endl;
        archivo << "Concepto: " << movimientos[n-1].getConcepto() << endl;
        archivo << "Valor: $" << movimientos[n-1].getValor() << endl;
        archivo << "Estado: " << movimientos[n-1].getEstado() << endl;
        archivo << "Canal: " << movimientos[n-1].getCanal() << endl;
        archivo << "Referencia: " << movimientos[n-1].getReferencia() << endl;
        archivo.close();
        cout << "Comprobante creado en comprobante.txt\n";
    }
    void filtrarMovimientos() {
        int op;
        cout << "1. Por tipo (Credito/Debito)\n2. Por concepto exacto\n3. Por monto minimo\n4. Por fecha\nOpcion: "; cin >> op;
        if (op == 1) {
            string tipo; cout << "Tipo: "; cin >> tipo;
            for (int i = 0; i < cantidadMovimientos; i++) if (movimientos[i].getTipo() == tipo) movimientos[i].mostrar(i + 1);
        } else if (op == 2) {
            string concepto; cout << "Palabra del concepto: "; cin >> concepto;
            for (int i = 0; i < cantidadMovimientos; i++) if (movimientos[i].getConcepto() == concepto) movimientos[i].mostrar(i + 1);
        } else if (op == 3) {
            double monto; cout << "Monto minimo: "; cin >> monto;
            for (int i = 0; i < cantidadMovimientos; i++) if (movimientos[i].getValor() >= monto) movimientos[i].mostrar(i + 1);
        } else if (op == 4) {
            string fecha; cout << "Fecha y hora (DD/MM/AAAA-HH:MM): "; cin >> fecha;
            for (int i = 0; i < cantidadMovimientos; i++) if (movimientos[i].getFecha() == fecha) movimientos[i].mostrar(i + 1);
        }
    }
    bool crearBolsillo(string n, double meta) {
        if (cantidadBolsillos < 10) { bolsillos[cantidadBolsillos] = Bolsillo(n, meta); cantidadBolsillos++; return true; }
        return false;
    }
    void menuBolsillos(string fecha) {
        int op;
        do {
            cout << "\n1. Crear bolsillo\n2. Agregar dinero\n3. Retirar dinero\n4. Listar bolsillos\n5. Bloquear/desbloquear bolsillo\n0. Volver\nOpcion: "; cin >> op;
            if (op == 1) {
                string n; double m; cout << "Nombre (una palabra): "; cin >> n; cout << "Meta: "; cin >> m;
                if (crearBolsillo(n, m)) cout << "Bolsillo creado.\n"; else cout << "Limite alcanzado.\n";
            } else if (op == 2 || op == 3) {
                string n; double v; cout << "Nombre del bolsillo: "; cin >> n; cout << "Valor: "; cin >> v;
                int p = -1; for (int i = 0; i < cantidadBolsillos; i++) if (bolsillos[i].getNombre() == n) p = i;
                if (p == -1) cout << "No existe.\n";
                else if (op == 2) {
                    if (v > 0 && saldo >= v) { saldo -= v; bolsillos[p].agregar(v); agregarMovimiento("Debito", "Ahorro bolsillo", v, fecha, "APLICADA"); cout << "Dinero separado.\n"; }
                    else cout << "Saldo insuficiente o valor incorrecto.\n";
                } else {
                    if (bolsillos[p].retirar(v)) { saldo += v; agregarMovimiento("Credito", "Retiro bolsillo", v, fecha, "APLICADA"); cout << "Dinero devuelto a la cuenta.\n"; }
                    else cout << "No se pudo retirar.\n";
                }
            } else if (op == 4) for (int i = 0; i < cantidadBolsillos; i++) bolsillos[i].mostrar();
            else if (op == 5) {
                string n; cout << "Nombre: "; cin >> n;
                for (int i = 0; i < cantidadBolsillos; i++) if (bolsillos[i].getNombre() == n) bolsillos[i].cambiarBloqueo();
            }
        } while (op != 0);
    }
    bool cerrar() {
        if (saldo == 0 && bloqueado == 0) { estado = "CERRADA"; return true; }
        return false;
    }
};

class CuentaAhorros : public Cuenta {
private:
    string ultimaFechaInteres;
public:
    CuentaAhorros() : Cuenta() { ultimaFechaInteres = ""; }
    CuentaAhorros(int n, string t, string a) : Cuenta(n, t, a) { ultimaFechaInteres = ""; }
    void aplicarInteres(string fecha) {
        string dia = fecha;
        if (fecha.length() >= 10) dia = fecha.substr(0, 10);
        if (getEstado() != "ACTIVA") cout << "La cuenta no esta activa.\n";
        else if (ultimaFechaInteres == dia) cout << "Ya se aplico interes en esta fecha.\n";
        else {
            double interes = getSaldo() * 0.01;
            actualizarSaldo(getSaldo() + interes);
            ultimaFechaInteres = dia;
            agregarMovimiento("Credito", "Interes 1 por ciento", interes, fecha, "APLICADA");
            cout << "Interes abonado: $" << interes << endl;
        }
    }};

class CuentaCorriente : public Cuenta {
private:
    double cupo, interesesCausados;
    int diasUsoCupo;
    string ultimaFechaCupo;
    string cheques[20], estadoCheques[20];
    double valorCheques[20];
    int totalCheques;
public:
    CuentaCorriente() : Cuenta() {
        cupo = 500000; totalCheques = 0;
        interesesCausados = 0; diasUsoCupo = 0; ultimaFechaCupo = "";
    }
    CuentaCorriente(int n, string t, string a) : Cuenta(n, t, a) {
        cupo = 500000; totalCheques = 0;
        interesesCausados = 0; diasUsoCupo = 0; ultimaFechaCupo = "";
    }
    bool retirar(double valor, string concepto, string fecha) {
        if (valor <= 0 || getEstado() != "ACTIVA" || valor > getSaldo() - getBloqueado() + cupo) return false;
        actualizarSaldo(getSaldo() - valor);
        if (getSaldo() < 0) {
            string dia = fecha;
            if (fecha.length() >= 10) dia = fecha.substr(0, 10);
            if (ultimaFechaCupo != dia) {
                diasUsoCupo++;
                ultimaFechaCupo = dia;
            }
            interesesCausados = interesesCausados + ((0 - getSaldo()) * 0.001);
        }
        agregarMovimiento("Debito", concepto, valor, fecha, "APLICADA");
        return true;
    }
    void consultarSobregiro() {
        cout << "Cupo aprobado: $" << cupo << endl;
        cout << "Cupo disponible: $" << getCupo() << endl;
        cout << "Dias con uso registrado: " << diasUsoCupo << endl;
        cout << "Intereses simulados causados: $" << interesesCausados << endl;
    }
    double getCupo() {
        if (getSaldo() < 0) return cupo + getSaldo();
        return cupo;
    }
    void menuCheques() {
        int op;
        do {
            cout << "\n1. Solicitar cheque\n2. Listar cheques\n3. Orden de no pago\n4. Marcar cheque pagado\n5. Consultar sobregiro\n0. Volver\nOpcion: ";
            cin >> op;
            if (op == 1 && totalCheques < 20) {
                double valor;
                cout << "Valor del cheque: "; cin >> valor;
                if (bloquearDinero(valor)) {
                    cheques[totalCheques] = "CHEQUE";
                    if (totalCheques < 9) cheques[totalCheques] = "CH" + string(1, char('1' + totalCheques));
                    valorCheques[totalCheques] = valor;
                    estadoCheques[totalCheques] = "EN CANJE";
                    cout << "Cheque creado: " << cheques[totalCheques] << endl;
                    totalCheques++;
                } else cout << "No hay saldo disponible para respaldar el cheque.\n";
            } else if (op == 2) {
                for (int i = 0; i < totalCheques; i++)
                    cout << cheques[i] << " - " << estadoCheques[i] << " - $" << valorCheques[i] << endl;
            } else if (op == 3) {
                string num; cout << "Numero de cheque: "; cin >> num;
                for (int i = 0; i < totalCheques; i++) {
                    if (cheques[i] == num && estadoCheques[i] == "EN CANJE") {
                        liberarDinero(valorCheques[i]);
                        estadoCheques[i] = "ANULADO";
                        cout << "Orden de no pago registrada y fondos liberados.\n";
                    }
                }
            } else if (op == 4) {
                string num, fecha;
                cout << "Numero de cheque: "; cin >> num;
                cout << "Fecha y hora (DD/MM/AAAA-HH:MM): "; cin >> fecha;
                for (int i = 0; i < totalCheques; i++) {
                    if (cheques[i] == num && estadoCheques[i] == "EN CANJE") {
                        liberarDinero(valorCheques[i]);
                        if (retirar(valorCheques[i], "Cheque pagado", fecha)) {
                            estadoCheques[i] = "PAGADO";
                            cout << "Cheque pagado.\n";
                        } else cout << "No se pudo pagar el cheque.\n";
                    }
                }
            } else if (op == 5) {
                consultarSobregiro();
            }
        } while (op != 0);
    }
    void aplicarCanjesPendientes(string fecha) {
        for (int i = 0; i < totalCheques; i++) {
            if (estadoCheques[i] == "EN CANJE") {
                liberarDinero(valorCheques[i]);
                if (retirar(valorCheques[i], "Cheque aplicado en canje", fecha)) {
                    estadoCheques[i] = "PAGADO";
                    cout << "Canje aplicado: " << cheques[i] << endl;
                } else {
                    cout << "No se pudo aplicar el canje: " << cheques[i] << endl;
                }
            }
        }
    }
};

class Banco {
private:
    Administrador admin;
    Trabajador trabajadores[15]; Cliente clientes[40];
    CuentaAhorros ahorros[60]; CuentaCorriente corrientes[60];
    int totalTrabajadores, totalClientes, totalAhorros, totalCorrientes, siguienteCuenta;
    string pqrUsuario[100], pqrTexto[100], pqrEstado[100], pqrRespuesta[100]; int totalPQR;
    string destinoNombre[50], destinoTitular[50], destinoUsuario[50], destinoBanco[50];
    int destinoCuenta[50];
    bool destinoExterno[50];
    int totalDestinos;
    string programadasUsuario[50], programadasFecha[50], programadasFrecuencia[50];
    int programadasOrigen[50], programadasDestino[50];
    double programadasValor[50]; string programadasEstado[50]; int totalProgramadas;
    string alertas[100]; int totalAlertas;
    int domCuenta[50];
    string domUsuario[50], domServicio[50], domEstado[50], domUltimaFecha[50];
    double domValor[50], domTope[50];
    int totalDomiciliaciones;

    int buscarCliente(string u) {
        for (int i = 0; i < totalClientes; i++) if (clientes[i].getUsuario() == u && clientes[i].getActivo()) return i;
        return -1;
    }
    int buscarAhorro(int n) { for (int i = 0; i < totalAhorros; i++) if (ahorros[i].getNumero() == n) return i; return -1; }
    int buscarCorriente(int n) { for (int i = 0; i < totalCorrientes; i++) if (corrientes[i].getNumero() == n) return i; return -1; }
    bool esTitular(string u, int n) {
        int p = buscarAhorro(n); if (p != -1) return ahorros[p].getTitular() == u && ahorros[p].getEstado() != "CERRADA";
        p = buscarCorriente(n); if (p != -1) return corrientes[p].getTitular() == u && corrientes[p].getEstado() != "CERRADA";
        return false;
    }
    bool retirarCuenta(string u, int n, double v, string concepto, string fecha) {
        int p = buscarAhorro(n);
        if (p != -1 && ahorros[p].getTitular() == u) return ahorros[p].retirar(v, concepto, fecha);
        p = buscarCorriente(n);
        if (p != -1 && corrientes[p].getTitular() == u) return corrientes[p].retirar(v, concepto, fecha);
        return false;
    }
    bool abonarCuenta(int n, double v, string concepto, string fecha) {
        int p = buscarAhorro(n); if (p != -1) return ahorros[p].depositar(v, concepto, fecha);
        p = buscarCorriente(n); if (p != -1) return corrientes[p].depositar(v, concepto, fecha);
        return false;
    }
    void registrarAlerta(string mensaje) { if (totalAlertas < 100) { alertas[totalAlertas] = mensaje; totalAlertas++; } }
    void menuAdmin() {
        int op;
        do {
            cout << "\n===== ADMINISTRADOR =====\n1. Crear trabajador\n2. Listar trabajadores\n3. Desactivar trabajador\n0. Salir\nOpcion: "; cin >> op;
            if (op == 1 && totalTrabajadores < 15) {
                string u,c,n,ca; cout << "Usuario: "; cin >> u; cout << "Clave: "; cin >> c; cout << "Nombre (sin espacios): "; cin >> n; cout << "Cargo: "; cin >> ca;
                bool existe = false;
                for (int i=0;i<totalTrabajadores;i++) if (trabajadores[i].getUsuario()==u) existe=true;
                if (buscarCliente(u) != -1 || u == "admin") existe=true;
                if (!existe) { trabajadores[totalTrabajadores] = Trabajador(u,c,n,ca); totalTrabajadores++; cout << "Trabajador creado.\n"; }
                else cout << "Ese usuario ya existe.\n";
            } else if (op == 2) {
                for (int i=0;i<totalTrabajadores;i++) {
                    cout << trabajadores[i].getUsuario() << " | " << trabajadores[i].getNombre()
                         << " | " << trabajadores[i].getCargo() << " | ";
                    if (trabajadores[i].getActivo()) cout << "Activo";
                    else cout << "Inactivo";
                    cout << endl;
                }
            } else if (op == 3) {
                string u; cout << "Usuario a desactivar: "; cin >> u; bool ok=false;
                for (int i=0;i<totalTrabajadores;i++) if (trabajadores[i].getUsuario()==u) { trabajadores[i].desactivar(); ok=true; }
                if (ok) cout << "Trabajador desactivado.\n";
                else cout << "No se encontro.\n";
            }
        } while (op != 0);
    }
    void menuTrabajador() {
        int op;
        do {
            cout << "\n===== TRABAJADOR =====\n1. Crear cliente\n2. Abrir cuenta de ahorros\n3. Abrir cuenta corriente\n4. Listar clientes y cuentas\n5. Bloquear/desbloquear cuenta\n6. Aplicar intereses\n7. Gestionar PQR\n8. Aplicar transferencias programadas\n9. Generar certificado de cliente\n10. Procesar debitos automaticos\n11. Bloquear dinero de una cuenta\n12. Liberar dinero bloqueado\n13. Aplicar canjes pendientes\n0. Salir\nOpcion: "; cin >> op;
            if (op == 1 && totalClientes < 40) {
                string u,c,n,d,t; cout << "Usuario: "; cin >> u; cout << "Clave: "; cin >> c; cout << "Nombre (sin espacios): "; cin >> n; cout << "Documento: "; cin >> d; cout << "Telefono: "; cin >> t;
                bool repetido = (buscarCliente(u) != -1 || u == "admin");
                for(int i=0;i<totalTrabajadores;i++) if(trabajadores[i].getUsuario()==u) repetido=true;
                if (!repetido) { clientes[totalClientes]=Cliente(u,c,n,d,t); totalClientes++; cout << "Cliente creado.\n"; }
                else cout << "El usuario ya existe.\n";
            } else if (op == 2 || op == 3) {
                string u,a; cout << "Usuario del cliente: "; cin >> u; cout << "Alias de la cuenta: "; cin >> a;
                if (buscarCliente(u) == -1) cout << "Cliente no encontrado.\n";
                else if (op == 2 && totalAhorros < 60) { ahorros[totalAhorros]=CuentaAhorros(siguienteCuenta,u,a); cout << "Cuenta de ahorros: " << siguienteCuenta << endl; totalAhorros++; siguienteCuenta++; }
                else if (op == 3 && totalCorrientes < 60) { corrientes[totalCorrientes]=CuentaCorriente(siguienteCuenta,u,a); cout << "Cuenta corriente: " << siguienteCuenta << endl; totalCorrientes++; siguienteCuenta++; }
                else cout << "No hay espacio para mas cuentas.\n";
            } else if (op == 4) {
                cout << "CLIENTES\n"; for(int i=0;i<totalClientes;i++) cout << clientes[i].getNombre() << " | " << clientes[i].getUsuario() << " | Documento: " << clientes[i].getDocumento() << endl;
                cout << "CUENTAS AHORROS\n"; for(int i=0;i<totalAhorros;i++) ahorros[i].mostrarDatos();
                cout << "CUENTAS CORRIENTES\n"; for(int i=0;i<totalCorrientes;i++) { corrientes[i].mostrarDatos(); cout << "Cupo: $" << corrientes[i].getCupo() << endl; }
            } else if (op == 5) {
                int n; cout << "Numero de cuenta: "; cin >> n; int p=buscarAhorro(n);
                if(p!=-1) { ahorros[p].cambiarBloqueo(); cout << "Estado actualizado.\n"; }
                else { p=buscarCorriente(n); if(p!=-1) { corrientes[p].cambiarBloqueo(); cout << "Estado actualizado.\n"; } else cout << "Cuenta no encontrada.\n"; }
            } else if (op == 6) {
                string fecha; cout << "Fecha y hora (DD/MM/AAAA-HH:MM): "; cin >> fecha; for(int i=0;i<totalAhorros;i++) ahorros[i].aplicarInteres(fecha);
            } else if (op == 7) {
                for(int i=0;i<totalPQR;i++) cout << i+1 << ". " << pqrUsuario[i] << " | " << pqrTexto[i] << " | " << pqrEstado[i] << " | Respuesta: " << pqrRespuesta[i] << endl;
                int n; cout << "Numero de PQR para responder (0 salir): "; cin >> n;
                if(n>0 && n<=totalPQR) { cout << "Respuesta (una palabra): "; cin >> pqrRespuesta[n-1]; pqrEstado[n-1]="RESPONDIDA"; cout << "PQR actualizada.\n"; }
            } else if (op == 8) {
                string fecha; cout << "Fecha para aplicar (DD/MM/AAAA): "; cin >> fecha;
                for(int i=0;i<totalProgramadas;i++) if(programadasEstado[i]=="PROGRAMADA" && programadasFecha[i]==fecha) {
                    int origen=programadasOrigen[i], destino=programadasDestino[i];
                    if(retirarCuenta(programadasUsuario[i],origen,programadasValor[i],"Transferencia programada",fecha)) {
                        bool destinoEsExterno = false;
                        for (int j=0;j<totalDestinos;j++) {
                            if (destinoCuenta[j]==destino && destinoUsuario[j]==programadasUsuario[i]
                                && destinoExterno[j]) destinoEsExterno=true;
                        }
                        bool destinoOk = false;
                        if (destinoEsExterno) destinoOk = true;
                        else destinoOk = abonarCuenta(destino,programadasValor[i],"Transferencia recibida",fecha);
                        if(destinoOk) {
                            if(programadasFrecuencia[i]=="UNICA") {
                                programadasEstado[i]="APLICADA";
                                cout << "Transferencia aplicada.\n";
                            } else {
                                cout << "Transferencia recurrente aplicada.\n";
                                cout << "Ingrese la siguiente fecha programada: ";
                                cin >> programadasFecha[i];
                            }
                        } else {
                            abonarCuenta(origen,programadasValor[i],"Devolucion transferencia",fecha);
                            programadasEstado[i]="RECHAZADA";
                        }
                    } else programadasEstado[i]="RECHAZADA";
                }
            } else if (op == 9) {
                string u; cout << "Usuario del cliente: "; cin >> u; int p=buscarCliente(u);
                if(p!=-1) { ofstream f("certificado.txt"); f << "CERTIFICADO DE CLIENTE\nNombre: " << clientes[p].getNombre() << "\nDocumento: " << clientes[p].getDocumento() << "\nEstado: ACTIVO\n"; f.close(); cout << "Certificado creado en certificado.txt\n"; }
                else cout << "Cliente no encontrado.\n";
            } else if (op == 10) {
                string fecha; cout << "Fecha de proceso (DD/MM/AAAA-HH:MM): "; cin >> fecha;
                string dia = fecha;
                if (fecha.length() >= 10) dia = fecha.substr(0, 10);
                for (int i = 0; i < totalDomiciliaciones; i++) {
                    if (domEstado[i] == "ACTIVA" && domUltimaFecha[i] != dia) {
                        if (domValor[i] <= domTope[i] && retirarCuenta(domUsuario[i], domCuenta[i], domValor[i], "Debito automatico " + domServicio[i], fecha)) {
                            domUltimaFecha[i] = dia; cout << "Debito automatico aplicado: " << domServicio[i] << endl;
                        } else cout << "No se pudo aplicar domiciliacion de " << domServicio[i] << endl;
                    }
                }
            } else if (op == 11 || op == 12) {
                int n; double valor;
                cout << "Numero de cuenta: "; cin >> n;
                cout << "Valor: "; cin >> valor;
                int q = buscarAhorro(n);
                bool resultado = false;
                if (q != -1) {
                    if (op == 11) resultado = ahorros[q].bloquearDinero(valor);
                    else resultado = ahorros[q].liberarDinero(valor);
                } else {
                    q = buscarCorriente(n);
                    if (q != -1) {
                        if (op == 11) resultado = corrientes[q].bloquearDinero(valor);
                        else resultado = corrientes[q].liberarDinero(valor);
                    }
                }
                if (resultado) cout << "Operacion realizada.\n";
                else cout << "No se pudo realizar. Revise el saldo y la cuenta.\n";
            } else if (op == 13) {
                string fecha;
                cout << "Fecha y hora (DD/MM/AAAA-HH:MM): "; cin >> fecha;
                for (int i = 0; i < totalCorrientes; i++)
                    corrientes[i].aplicarCanjesPendientes(fecha);
            }
        } while(op!=0);
    }
    void mostrarCuentas(string u) {
        bool hay=false;
        for(int i=0;i<totalAhorros;i++) if(ahorros[i].getTitular()==u && ahorros[i].getEstado()!="CERRADA") { ahorros[i].mostrarDatos(); hay=true; }
        for(int i=0;i<totalCorrientes;i++) if(corrientes[i].getTitular()==u && corrientes[i].getEstado()!="CERRADA") { corrientes[i].mostrarDatos(); cout << "Cupo de sobregiro: $" << corrientes[i].getCupo() << endl; hay=true; }
        if(!hay) cout << "No tiene cuentas activas.\n";
    }
    void transferir(string u, string fecha) {
        int origen, destino;
        double valor;
        cout << "Cuenta de origen: "; cin >> origen;
        cout << "Cuenta destino: "; cin >> destino;
        cout << "Valor: "; cin >> valor;

        if (origen == destino || !esTitular(u, origen)) {
            cout << "Revise las cuentas ingresadas.\n";
            return;
        }

        bool registrado = false;
        bool externo = false;
        string bancoDestino = "UNIVALLE";
        if (esTitular(u, destino)) registrado = true;
        for (int i = 0; i < totalDestinos; i++) {
            if (destinoCuenta[i] == destino && destinoUsuario[i] == u) {
                registrado = true;
                externo = destinoExterno[i];
                bancoDestino = destinoBanco[i];
            }
        }
        if (!registrado) {
            cout << "La cuenta destino no esta inscrita.\n";
            return;
        }

        int posCliente = buscarCliente(u);
        if (posCliente == -1) return;
        clientes[posCliente].tarjetaPreparar(fecha);
        if (!clientes[posCliente].tarjetaPuedeTransferir(valor)) {
            cout << "Tarjeta bloqueada o tope diario de transferencias superado.\n";
            return;
        }

        if (retirarCuenta(u, origen, valor, "Transferencia enviada a " + bancoDestino, fecha)) {
            if (externo) {
                clientes[posCliente].tarjetaRegistrarTransferencia(valor);
                cout << "Transferencia interbancaria aplicada (simulacion) a " << bancoDestino << ".\n";
                registrarAlerta("Transferencia interbancaria realizada por " + u);
            } else if (abonarCuenta(destino, valor, "Transferencia recibida", fecha)) {
                clientes[posCliente].tarjetaRegistrarTransferencia(valor);
                cout << "Transferencia realizada.\n";
                registrarAlerta("Transferencia realizada por el usuario " + u);
            } else {
                abonarCuenta(origen, valor, "Devolucion transferencia", fecha);
                cout << "No se encontro destino. Se devolvio el dinero.\n";
            }
        } else cout << "Saldo insuficiente o cuenta bloqueada.\n";
    }

    void menuCliente(int p) {
        string u=clientes[p].getUsuario(); int op;
        do {
            cout << "\n===== CLIENTE: " << clientes[p].getNombre() << " =====\n1. Consultar cuentas y saldos\n2. Historial de movimientos\n3. Filtrar movimientos\n4. Transferir a cuenta propia o inscrita\n5. Inscribir cuenta destino\n6. Programar transferencia\n7. Pagar servicio\n8. Funciones de ahorros (interes/bolsillos)\n9. Funciones de corriente (cheques)\n10. Gestionar tarjeta debito\n11. Seguridad, alertas y dispositivos\n12. Registrar PQR\n13. Solicitar cierre de cuenta\n14. Generar extracto\n15. Consignar dinero\n16. Cambiar alias de cuenta\n17. Transferencia interbancaria simulada\n18. Crear debito automatico\n19. Ver/cancelar debitos automaticos\n20. Marcar cuenta principal\n21. Generar comprobante de movimiento\n22. Retirar dinero con tarjeta\n23. Gestionar transferencias programadas\n24. Eliminar destinatario\n0. Cerrar sesion\nOpcion: "; cin >> op;
            string fecha;
            if(op==1) mostrarCuentas(u);
            else if(op==2 || op==3) {
                int n; cout << "Numero de cuenta: "; cin >> n; int q=buscarAhorro(n);
                if(q!=-1 && ahorros[q].getTitular()==u) { if(op==2) ahorros[q].mostrarMovimientos(); else ahorros[q].filtrarMovimientos(); }
                else { q=buscarCorriente(n); if(q!=-1 && corrientes[q].getTitular()==u) { if(op==2) corrientes[q].mostrarMovimientos(); else corrientes[q].filtrarMovimientos(); } else cout << "Cuenta no encontrada.\n"; }
            } else if(op==4) { cout << "Fecha y hora (DD/MM/AAAA-HH:MM): "; cin >> fecha; transferir(u,fecha); }
            else if(op==5 && totalDestinos<50) {
                string nom,tit,bancoDestino;
                int num;
                cout << "Nombre del destinatario: "; cin >> nom;
                cout << "Titular: "; cin >> tit;
                cout << "Banco (escriba UNIVALLE si es de este banco): "; cin >> bancoDestino;
                cout << "Numero de cuenta: "; cin >> num;
                bool valido = false;
                bool externo = false;
                if (bancoDestino == "UNIVALLE") {
                    if (buscarAhorro(num) != -1 || buscarCorriente(num) != -1) valido = true;
                } else {
                    valido = true;
                    externo = true;
                }
                if (valido) {
                    destinoNombre[totalDestinos] = nom;
                    destinoTitular[totalDestinos] = tit;
                    destinoUsuario[totalDestinos] = u;
                    destinoBanco[totalDestinos] = bancoDestino;
                    destinoCuenta[totalDestinos] = num;
                    destinoExterno[totalDestinos] = externo;
                    totalDestinos++;
                    cout << "Destinatario inscrito.\n";
                } else cout << "La cuenta interna no existe.\n";
            } else if(op==6 && totalProgramadas<50) {
                int ori,des; double val; string frecuencia;
                cout << "Cuenta origen: "; cin >> ori;
                cout << "Cuenta destino: "; cin >> des;
                cout << "Valor: "; cin >> val;
                cout << "Fecha programada (DD/MM/AAAA): "; cin >> fecha;
                cout << "Frecuencia (UNICA, QUINCENAL o MENSUAL): "; cin >> frecuencia;
                bool destinoValido = esTitular(u,des);
                for(int i=0;i<totalDestinos;i++)
                    if(destinoCuenta[i]==des && destinoUsuario[i]==u) destinoValido=true;
                if(esTitular(u,ori) && destinoValido && ori!=des && val>0
                   && (frecuencia=="UNICA" || frecuencia=="QUINCENAL" || frecuencia=="MENSUAL")) {
                    programadasUsuario[totalProgramadas]=u;
                    programadasOrigen[totalProgramadas]=ori;
                    programadasDestino[totalProgramadas]=des;
                    programadasValor[totalProgramadas]=val;
                    programadasFecha[totalProgramadas]=fecha;
                    programadasFrecuencia[totalProgramadas]=frecuencia;
                    programadasEstado[totalProgramadas]="PROGRAMADA";
                    totalProgramadas++;
                    cout << "Transferencia programada. El trabajador debe aplicarla en la fecha indicada.\n";
                } else cout << "Datos incorrectos o cuenta destino no inscrita.\n";
            } else if(op==7) {
                int n; double v; string servicio, referencia;
                cout << "Cuenta: "; cin >> n;
                cout << "Tipo (SERVICIO/PSE/QR/IMPUESTO/CREDITO): "; cin >> servicio;
                cout << "Referencia: "; cin >> referencia;
                cout << "Valor: "; cin >> v;
                cout << "Fecha y hora (DD/MM/AAAA-HH:MM): "; cin >> fecha;
                clientes[p].tarjetaPreparar(fecha);
                if (!clientes[p].tarjetaPuedeComprar(v)) cout << "Tarjeta bloqueada o tope diario de compras superado.\n";
                else if(retirarCuenta(u,n,v,"Pago " + servicio + " ref " + referencia,fecha)) {
                    clientes[p].tarjetaRegistrarCompra(v);
                    cout << "Pago simulado aplicado.\n";
                    registrarAlerta("Pago realizado por " + u);
                } else cout << "No se pudo pagar.\n";
            } else if(op==8) {
                int n; cout << "Cuenta de ahorros: "; cin >> n; int q=buscarAhorro(n);
                if(q!=-1 && ahorros[q].getTitular()==u) { int x; cout << "1. Aplicar interes\n2. Administrar bolsillos\nOpcion: "; cin >> x; if(x==1) { cout << "Fecha y hora (DD/MM/AAAA-HH:MM): "; cin >> fecha; ahorros[q].aplicarInteres(fecha); } else if(x==2) { cout << "Fecha y hora (DD/MM/AAAA-HH:MM): "; cin >> fecha; ahorros[q].menuBolsillos(fecha); } }
                else cout << "No es una cuenta de ahorros suya.\n";
            } else if(op==9) {
                int n; cout << "Cuenta corriente: "; cin >> n; int q=buscarCorriente(n);
                if(q!=-1 && corrientes[q].getTitular()==u) corrientes[q].menuCheques(); else cout << "No es una cuenta corriente suya.\n";
            } else if(op==10) {
                int x; cout << "1. Congelar/descongelar\n2. Bloqueo definitivo por perdida/robo\n3. Cambiar PIN\n4. Configuracion y topes\n5. Generar retiro sin tarjeta (OTP)\nOpcion: "; cin >> x;
                if(x==1) clientes[p].cambiarEstadoTarjeta(); else if(x==2) clientes[p].bloquearTarjetaDefinitivo(); else if(x==3) clientes[p].cambiarPinTarjeta(); else if(x==4) clientes[p].configurarTarjeta(); else if(x==5) clientes[p].generarOTPTarjeta();
            } else if(op==11) {
                int x;
                cout << "1. Ver alertas\n2. Registrar dispositivo\n3. Cerrar sesiones remotas\n4. Activar token/biometria\n5. Configurar SMS/correo/notificaciones\n6. Listar dispositivos\nOpcion: ";
                cin >> x;
                if(x==1) {
                    for(int i=0;i<totalAlertas;i++) cout << alertas[i] << endl;
                    if(totalAlertas==0) cout << "No hay alertas.\n";
                } else if(x==2) clientes[p].registrarDispositivo();
                else if(x==3) clientes[p].cerrarDispositivos();
                else if(x==4) cout << "Token digital/biometria activado (simulacion).\n";
                else if(x==5) clientes[p].configurarAlertas();
                else if(x==6) clientes[p].mostrarDispositivos();
            } else if(op==12 && totalPQR<100) {
                string texto; cout << "Describa su solicitud (una palabra): "; cin >> texto;
                pqrUsuario[totalPQR]=u; pqrTexto[totalPQR]=texto; pqrEstado[totalPQR]="PENDIENTE"; pqrRespuesta[totalPQR]="Sin respuesta"; totalPQR++; cout << "PQR registrada.\n";
            } else if(op==13) {
                int n; cout << "Numero de cuenta: "; cin >> n; int q=buscarAhorro(n);
                bool pendiente=false;
                for(int i=0;i<totalProgramadas;i++)
                    if(programadasEstado[i]=="PROGRAMADA" && (programadasOrigen[i]==n || programadasDestino[i]==n)) pendiente=true;
                for(int i=0;i<totalDomiciliaciones;i++)
                    if(domCuenta[i]==n && domEstado[i]=="ACTIVA") pendiente=true;
                if(pendiente) cout << "No se puede cerrar: tiene operaciones pendientes.\n";
                else if(q!=-1 && ahorros[q].getTitular()==u)
                    if (ahorros[q].cerrar()) cout << "Cuenta cerrada.\n";
                    else cout << "No se puede cerrar: saldo o dinero bloqueado diferente de cero.\n";
                else {
                    q=buscarCorriente(n);
                    if(q!=-1 && corrientes[q].getTitular()==u)
                        if (corrientes[q].cerrar()) cout << "Cuenta cerrada.\n";
                        else cout << "No se puede cerrar: saldo o dinero bloqueado diferente de cero.\n";
                    else cout << "Cuenta no encontrada.\n";
                }
            } else if(op==14) {
                int n; string mes;
                cout << "Numero de cuenta: "; cin >> n;
                cout << "Mes a consultar (MM/AAAA) o TODOS: "; cin >> mes;
                int q=buscarAhorro(n); double s=-1; string tipo;
                if(q!=-1 && ahorros[q].getTitular()==u) {
                    s=ahorros[q].getSaldo(); tipo="Ahorros";
                } else {
                    q=buscarCorriente(n);
                    if(q!=-1 && corrientes[q].getTitular()==u) {
                        s=corrientes[q].getSaldo(); tipo="Corriente";
                    }
                }
                if(s>=0) {
                    ofstream f("extracto.txt");
                    f << "EXTRACTO BANCARIO\nTitular: " << u << "\nCuenta: " << n
                      << "\nTipo: " << tipo << "\nSaldo contable: $" << s
                      << "\nPeriodo: " << mes << "\nMOVIMIENTOS\n";
                    if(tipo=="Ahorros") ahorros[q].exportarMovimientos(f,mes);
                    else corrientes[q].exportarMovimientos(f,mes);
                    f.close();
                    cout << "Extracto generado en extracto.txt\n";
                } else cout << "Cuenta no encontrada.\n";
            } else if(op==15) {
                int n; double v; cout << "Cuenta para consignar: "; cin >> n; cout << "Valor: "; cin >> v; cout << "Fecha y hora (DD/MM/AAAA-HH:MM): "; cin >> fecha;
                if(esTitular(u,n) && abonarCuenta(n,v,"Consignacion en efectivo",fecha)) { cout << "Consignacion realizada.\n"; registrarAlerta("Consignacion realizada por " + u); }
                else cout << "No se pudo consignar. Revise la cuenta y el valor.\n";
            } else if(op==16) {
                int n; string a; cout << "Numero de cuenta: "; cin >> n; cout << "Nuevo alias (una palabra): "; cin >> a; int q=buscarAhorro(n);
                if(q!=-1 && ahorros[q].getTitular()==u) { ahorros[q].setAlias(a); cout << "Alias actualizado.\n"; }
                else { q=buscarCorriente(n); if(q!=-1 && corrientes[q].getTitular()==u) { corrientes[q].setAlias(a); cout << "Alias actualizado.\n"; } else cout << "Cuenta no encontrada.\n"; }
            } else if(op==17) {
                int n; double v; string bancoDestino, llave;
                cout << "Cuenta de origen: "; cin >> n; cout << "Banco destino: "; cin >> bancoDestino; cout << "Llave/alias/celular destino: "; cin >> llave; cout << "Valor: "; cin >> v; cout << "Fecha y hora (DD/MM/AAAA-HH:MM): "; cin >> fecha;
                clientes[p].tarjetaPreparar(fecha);
                if (!clientes[p].tarjetaPuedeTransferir(v)) cout << "Tarjeta bloqueada o tope diario superado.\n";
                else if(esTitular(u,n) && retirarCuenta(u,n,v,"Transferencia interbancaria a " + bancoDestino + " destino " + llave,fecha)) {
                    clientes[p].tarjetaRegistrarTransferencia(v);
                    cout << "Transferencia interbancaria simulada. Destino: " << llave << endl;
                    registrarAlerta("Transferencia interbancaria de " + u);
                } else cout << "No se pudo realizar la transferencia.\n";
            } else if(op==18 && totalDomiciliaciones<50) {
                int n; double v,tope; string servicio; cout << "Cuenta: "; cin >> n; cout << "Servicio: "; cin >> servicio; cout << "Valor recurrente: "; cin >> v; cout << "Tope maximo autorizado: "; cin >> tope;
                if(esTitular(u,n) && v>0 && tope>=v) { domCuenta[totalDomiciliaciones]=n; domUsuario[totalDomiciliaciones]=u; domServicio[totalDomiciliaciones]=servicio; domValor[totalDomiciliaciones]=v; domTope[totalDomiciliaciones]=tope; domEstado[totalDomiciliaciones]="ACTIVA"; domUltimaFecha[totalDomiciliaciones]=""; totalDomiciliaciones++; cout << "Debito automatico autorizado. El trabajador lo procesa en la fecha de vencimiento.\n"; }
                else cout << "Datos incorrectos o cuenta no valida.\n";
            } else if(op==19) {
                for(int i=0;i<totalDomiciliaciones;i++)
                    if(domUsuario[i]==u) cout << i+1 << ". " << domServicio[i] << " | Cuenta " << domCuenta[i] << " | $" << domValor[i] << " | Tope $" << domTope[i] << " | " << domEstado[i] << endl;
                int n; cout << "Numero de debito para cancelar (0 salir): "; cin >> n;
                if(n>0 && n<=totalDomiciliaciones && domUsuario[n-1]==u) {
                    domEstado[n-1]="CANCELADA";
                    cout << "Debito automatico cancelado.\n";
                }
            } else if(op==20) {
                int n; cout << "Numero de cuenta que sera principal: "; cin >> n;
                if (!esTitular(u,n)) cout << "La cuenta no pertenece al cliente.\n";
                else {
                    for(int i=0;i<totalAhorros;i++) if(ahorros[i].getTitular()==u) ahorros[i].setPrincipal(false);
                    for(int i=0;i<totalCorrientes;i++) if(corrientes[i].getTitular()==u) corrientes[i].setPrincipal(false);
                    int q=buscarAhorro(n);
                    if(q!=-1) ahorros[q].setPrincipal(true);
                    else { q=buscarCorriente(n); if(q!=-1) corrientes[q].setPrincipal(true); }
                    cout << "Cuenta principal actualizada.\n";
                }
            } else if(op==21) {
                int n; cout << "Numero de cuenta: "; cin >> n; int q=buscarAhorro(n);
                if(q!=-1 && ahorros[q].getTitular()==u) ahorros[q].generarComprobante();
                else {
                    q=buscarCorriente(n);
                    if(q!=-1 && corrientes[q].getTitular()==u) corrientes[q].generarComprobante();
                    else cout << "Cuenta no encontrada.\n";
                }
            } else if(op==22) {
                int n; double valor;
                cout << "Numero de cuenta: "; cin >> n;
                cout << "Valor a retirar: "; cin >> valor;
                cout << "Fecha y hora (DD/MM/AAAA-HH:MM): "; cin >> fecha;
                clientes[p].tarjetaPreparar(fecha);
                if (!clientes[p].tarjetaPuedeRetirar(valor)) cout << "Tarjeta bloqueada o tope diario superado.\n";
                else if (retirarCuenta(u,n,valor,"Retiro en cajero",fecha)) {
                    clientes[p].tarjetaRegistrarRetiro(valor);
                    cout << "Retiro realizado.\n";
                    registrarAlerta("Retiro realizado por " + u);
                } else cout << "Saldo insuficiente o cuenta bloqueada.\n";
            } else if(op==23) {
                for(int i=0;i<totalProgramadas;i++) {
                    if(programadasUsuario[i]==u)
                        cout << i+1 << ". Cuenta " << programadasOrigen[i] << " a " << programadasDestino[i]
                             << " | $" << programadasValor[i] << " | Fecha: " << programadasFecha[i]
                             << " | " << programadasFrecuencia[i] << " | " << programadasEstado[i] << endl;
                }
                int n, accion;
                cout << "Numero de transferencia (0 salir): "; cin >> n;
                if(n>0 && n<=totalProgramadas && programadasUsuario[n-1]==u
                   && programadasEstado[n-1]=="PROGRAMADA") {
                    cout << "1. Cancelar  2. Editar valor y fecha: "; cin >> accion;
                    if(accion==1) {
                        programadasEstado[n-1]="CANCELADA";
                        cout << "Transferencia cancelada.\n";
                    } else if(accion==2) {
                        cout << "Nuevo valor: "; cin >> programadasValor[n-1];
                        cout << "Nueva fecha (DD/MM/AAAA): "; cin >> programadasFecha[n-1];
                        cout << "Transferencia actualizada.\n";
                    }
                }
            } else if(op==24) {
                for(int i=0;i<totalDestinos;i++) {
                    if(destinoUsuario[i]==u)
                        cout << i+1 << ". " << destinoNombre[i] << " | " << destinoBanco[i]
                             << " | Cuenta " << destinoCuenta[i] << endl;
                }
                int n;
                cout << "Numero de destinatario para eliminar (0 salir): "; cin >> n;
                if(n>0 && n<=totalDestinos && destinoUsuario[n-1]==u) {
                    for(int i=n-1;i<totalDestinos-1;i++) {
                        destinoNombre[i]=destinoNombre[i+1];
                        destinoTitular[i]=destinoTitular[i+1];
                        destinoUsuario[i]=destinoUsuario[i+1];
                        destinoBanco[i]=destinoBanco[i+1];
                        destinoCuenta[i]=destinoCuenta[i+1];
                        destinoExterno[i]=destinoExterno[i+1];
                    }
                    totalDestinos--;
                    cout << "Destinatario eliminado.\n";
                }
            }
        } while(op!=0);
    }
public:
    Banco() {
        totalTrabajadores=0; totalClientes=0; totalAhorros=0; totalCorrientes=0; siguienteCuenta=1001;
        totalPQR=0; totalDestinos=0; totalProgramadas=0; totalAlertas=0; totalDomiciliaciones=0;
    }
    ~Banco() {
        cout << "\nEl sistema bancario ha finalizado. Los datos de esta sesion se borran.\n";
    }
    void iniciar() {
        int op;
        do {
            cout << "\n=================================\n       BANCO UNIVALLE\n=================================\n1. Iniciar sesion\n0. Salir\nOpcion: "; cin >> op;
            if(op==1) {
                string u,c; cout << "Usuario: "; cin >> u; cout << "Clave: "; cin >> c; bool entro=false;
                if(u==admin.getUsuario() && c==admin.getClave()) { menuAdmin(); entro=true; }
                else {
                    for(int i=0;i<totalTrabajadores;i++) if(trabajadores[i].getUsuario()==u && trabajadores[i].getClave()==c && trabajadores[i].getActivo()) { menuTrabajador(); entro=true; break; }
                    int p=buscarCliente(u); if(!entro && p!=-1 && clientes[p].getClave()==c) { menuCliente(p); entro=true; }
                }
                if(!entro) { cout << "Usuario o clave incorrectos.\n"; registrarAlerta("Intento fallido de acceso para " + u); }
            }
        } while(op!=0);
        cout << "Gracias por utilizar Banco Univalle.\n";
    }
};

int main() {
    Banco banco;
    banco.iniciar();
    return 0;
}
