#include <iostream>
#include "pruebasEscrutinio.h"

void pruebasIniciarEscrutinio(Escrutinio &e){
    iniciar(e);
    if(numPartidos(e)!=0 || obtenerEscanos(e)!=0 || obtenerBarrera(e)!=0.0 ||
       obtenerCenso(e)!=0 || obtenerBlancos(e)!=0 || obtenerNulos(e)!=0){
        cout<<"Prueba1-Error al iniciar el escrutinio"<<endl;
    }
    configurar(e, 4, 3.0, 1500);
    sumarBlancos(e, 10);
    sumarNulos(e, 5);
    sumarVotosPartido(e, "PAAA", 50);
    iniciar(e);
    if(numPartidos(e)!=0 || obtenerEscanos(e)!=0 || obtenerBarrera(e)!=0.0 ||
       obtenerCenso(e)!=0 || obtenerBlancos(e)!=0 || obtenerNulos(e)!=0){
        cout<<"Prueba2-Error al reiniciar el escrutinio"<<endl;
    }
    cout<<"Iniciar Escrutinio-Pruebas finalizadas"<<endl;
}

void pruebasConfigurar(Escrutinio &e){
    iniciar(e);
    configurar(e, 4, 3.0, 1500);
    if(obtenerEscanos(e)!=4 || obtenerBarrera(e)!=3.0 || obtenerCenso(e)!=1500){
        cout<<"Prueba1-Error al configurar el escrutinio"<<endl;
    }
    cout<<"Configurar-Pruebas finalizadas"<<endl;
}

void pruebasBlancosYNulos(Escrutinio &e){
    iniciar(e);
    sumarBlancos(e, 10);
    sumarNulos(e, 5);
    if(obtenerBlancos(e)!=10 || obtenerNulos(e)!=5){
        cout<<"Prueba1-Error al sumar blancos y nulos"<<endl;
    }
    sumarBlancos(e, 2);
    sumarNulos(e, 15);
    if(obtenerBlancos(e)!=12 || obtenerNulos(e)!=20){
        cout<<"Prueba2-Error al acumular blancos y nulos"<<endl;
    }
    sumarBlancos(e, 0);
    sumarNulos(e, 0);
    if(obtenerBlancos(e)!=12 || obtenerNulos(e)!=20){
        cout<<"Prueba3-Error al sumar 0 blancos y nulos"<<endl;
    }
    cout<<"Blancos y Nulos-Pruebas finalizadas"<<endl;
}

void pruebasSumarVotosPartido(Escrutinio &e){
    iniciar(e);
    sumarVotosPartido(e, "PAAA", 50);
    if(numPartidos(e)!=1 || verVotos(obtenerPartido(e, 0))!=50){
        cout<<"Prueba1-Error al insertar partido nuevo"<<endl;
    }
    sumarVotosPartido(e, "PAAA", 30);
    if(numPartidos(e)!=1 || verVotos(obtenerPartido(e, 0))!=80){
        cout<<"Prueba2-Error al acumular votos en partido existente"<<endl;
    }
    sumarVotosPartido(e, "PBBB", 120);
    if(numPartidos(e)!=2 || verVotos(obtenerPartido(e, 1))!=120){
        cout<<"Prueba3-Error al insertar segundo partido"<<endl;
    }
    sumarVotosPartido(e, "PBBB", 0);
    if(verVotos(obtenerPartido(e, 1))!=120){
        cout<<"Prueba4-Error al sumar 0 votos a partido"<<endl;
    }
    cout<<"Sumar Votos Partido-Pruebas finalizadas"<<endl;
}

void pruebasTotalesYParticipacion(Escrutinio &e){
    iniciar(e);
    configurar(e, 4, 3.0, 2000);
    sumarVotosPartido(e, "PAAA", 400);
    sumarVotosPartido(e, "PBBB", 500);
    sumarBlancos(e, 100);
    sumarNulos(e, 200);
    if(votosValidos(e)!=1000 || votosEmitidos(e)!=1200 || participacion(e)!=60.0){
        cout<<"Prueba1-Error al calcular totales o participacion"<<endl;
    }
    cout<<"Totales y Participacion-Pruebas finalizadas"<<endl;
}

void pruebasPorcentajePartido(Escrutinio &e){
    iniciar(e);
    sumarVotosPartido(e, "PAAA", 400);
    sumarVotosPartido(e, "PBBB", 500);
    sumarBlancos(e, 100);
    if(porcentajePartido(e, "PAAA")!=40.0){
        cout<<"Prueba1-Error al calcular porcentaje de partido existente"<<endl;
    }
    if(porcentajePartido(e, "PZZZ")!=0.0){
        cout<<"Prueba2-Error al calcular porcentaje de partido inexistente"<<endl;
    }
    cout<<"Porcentaje Partido-Pruebas finalizadas"<<endl;
}

void pruebasBarrera(Escrutinio &e){
    iniciar(e);
    configurar(e, 4, 3.0, 1500);
    sumarVotosPartido(e, "PBBB", 935);
    sumarVotosPartido(e, "PCCC", 30);
    sumarVotosPartido(e, "PDDD", 29);
    //Total validos = 935 + 30 + 29 = 994
    if(votosBarrera(e)!=30){
        cout<<"Prueba1-Error en votosBarrera (ceil)"<<endl;
    }
    if(!superaBarrera(e, 1)){
        cout<<"Prueba2-Error en superaBarrera (limite exacto 30 votos)"<<endl;
    }
    if(superaBarrera(e, 2)){
        cout<<"Prueba3-Error en superaBarrera (por debajo del limite 29 votos)"<<endl;
    }
    cout<<"Barrera-Pruebas finalizadas"<<endl;
}

void pruebasOrdenarPorVotos(Escrutinio &e){
    iniciar(e);
    sumarVotosPartido(e, "PDDD", 130);
    sumarVotosPartido(e, "PBBB", 420);
    sumarVotosPartido(e, "PAAA", 52);
    sumarVotosPartido(e, "PEEE", 350);
    ordenarPorVotos(e);
    if(verSiglas(obtenerPartido(e, 0))!="PBBB" ||
       verSiglas(obtenerPartido(e, 1))!="PEEE" ||
       verSiglas(obtenerPartido(e, 2))!="PDDD" ||
       verSiglas(obtenerPartido(e, 3))!="PAAA"){
        cout<<"Prueba1-Error al ordenar partidos por votos"<<endl;
    }
    cout<<"Ordenar por Votos-Pruebas finalizadas"<<endl;
}

void pruebasModificarPartido(Escrutinio &e){
    iniciar(e);
    sumarVotosPartido(e, "PAAA", 100);
    Partido aux = obtenerPartido(e, 0);
    incrementarEscanos(aux);
    modificarPartido(e, 0, aux);
    if(verEscanos(obtenerPartido(e, 0))!=1){
        cout<<"Prueba1-Error al modificar partido"<<endl;
    }
    cout<<"Modificar Partido-Pruebas finalizadas"<<endl;
}

void pruebasCargarFichero(Escrutinio &e){
    iniciar(e);
    configurar(e, 5, 3.0, 1000);
    bool cargado = cargarFichero(e, "no_existe.txt");
    if(cargado || obtenerEscanos(e)!=5){
        cout<<"Prueba1-Error al controlar fichero inexistente"<<endl;
    }
    cout<<"Cargar Fichero-Pruebas finalizadas"<<endl;
}

void pruebasGenerarResumen(Escrutinio &e){
    iniciar(e);
    configurar(e, 4, 3.0, 1500);
    sumarBlancos(e, 12);
    sumarNulos(e, 40);
    sumarVotosPartido(e, "PDDD", 130);
    sumarVotosPartido(e, "PBBB", 420);
    sumarVotosPartido(e, "PAAA", 52);
    sumarVotosPartido(e, "PEEE", 350);
    sumarVotosPartido(e, "PCCC", 30);

    bool ok1 = generarResumen(e, "resumen_prueba.txt");
    if(!ok1){
        cout<<"Prueba1-Error al generar resumen_prueba.txt"<<endl;
    }

    bool ok2 = generarResumen(e, "carpeta_falsa/resumen.txt");
    if(ok2){
        cout<<"Prueba2-Error al no detectar ruta invalida en generarResumen"<<endl;
    }
    cout<<"Generar Resumen-Pruebas finalizadas (revisar manualmente resumen_prueba.txt)"<<endl;
}

void pruebasGenerarResumenVacio(Escrutinio &e){
    iniciar(e);
    configurar(e, 2, 5.0, 100);
    sumarBlancos(e, 10);
    sumarNulos(e, 5);

    bool ok = generarResumen(e, "resumen_vacio_prueba.txt");
    if(!ok){
        cout<<"Prueba1-Error al generar resumen_vacio_prueba.txt"<<endl;
    }
    cout<<"Generar Resumen Vacio-Pruebas finalizadas (revisar manualmente resumen_vacio_prueba.txt)"<<endl;
}

void pruebasFiltrarPorBarrera(Escrutinio &e){
    VPartido filtrados;
    int nFiltrados = 0;

    iniciar(e);
    configurar(e, 4, 3.0, 1500);
    sumarVotosPartido(e, "PDDD", 130);
    sumarVotosPartido(e, "PZZZ", 12);
    sumarVotosPartido(e, "PBBB", 420);
    sumarVotosPartido(e, "PCCC", 30);
    sumarVotosPartido(e, "PAAA", 52);
    sumarVotosPartido(e, "PEEE", 350);

    filtrarPorBarrera(e, filtrados, nFiltrados);
    if(nFiltrados!=5 ||
       verSiglas(filtrados[0])!="PBBB" ||
       verSiglas(filtrados[1])!="PEEE" ||
       verSiglas(filtrados[2])!="PDDD" ||
       verSiglas(filtrados[3])!="PAAA" ||
       verSiglas(filtrados[4])!="PCCC"){
        cout<<"Prueba1-Error al filtrar por barrera (limite exacto y orden)"<<endl;
    }

    iniciar(e);
    configurar(e, 4, 50.0, 1000);
    sumarVotosPartido(e, "PAAA", 25);
    sumarVotosPartido(e, "PBBB", 25);
    sumarVotosPartido(e, "PCCC", 25);
    sumarVotosPartido(e, "PDDD", 25);
    filtrarPorBarrera(e, filtrados, nFiltrados);
    if(nFiltrados!=0){
        cout<<"Prueba2-Error al filtrar cuando ningun partido supera la barrera"<<endl;
    }
    cout<<"Filtrar por Barrera-Pruebas finalizadas"<<endl;
}

void pruebasGenerarReparto(Escrutinio &e){
    iniciar(e);
    configurar(e, 4, 3.0, 1500);
    sumarBlancos(e, 12);
    sumarNulos(e, 40);
    sumarVotosPartido(e, "PDDD", 130);
    sumarVotosPartido(e, "PBBB", 420);
    sumarVotosPartido(e, "PAAA", 52);
    sumarVotosPartido(e, "PEEE", 350);
    sumarVotosPartido(e, "PCCC", 30);

    bool ok1 = generarReparto(e, "reparto_prueba.txt");
    if(!ok1){
        cout<<"Prueba1-Error al generar reparto_prueba.txt"<<endl;
    }

    iniciar(e);
    configurar(e, 4, 90.0, 1000);
    sumarVotosPartido(e, "PAAA", 50);
    sumarVotosPartido(e, "PBBB", 50);
    bool ok2 = generarReparto(e, "reparto_vacio_prueba.txt");
    if(!ok2){
        cout<<"Prueba2-Error al generar reparto_vacio_prueba.txt"<<endl;
    }

    bool ok3 = generarReparto(e, "carpeta_falsa/reparto.txt");
    if(ok3){
        cout<<"Prueba3-Error al no detectar ruta invalida en generarReparto"<<endl;
    }
    cout<<"Generar Reparto-Pruebas finalizadas (revisar manualmente reparto_prueba.txt)"<<endl;
}