#ifndef POO_HPP
#define POOL_HPP

#include <vector>

/**
* @brief Clase interfaz para pools.
*/
class IPool{
    public:
    virtual ~IPool() = default;
};

template <typename TComponent>

/**
* @brief Clase que funciona como una lista enplantillada
*/
class Pool : public IPool {
    private:
    std::vector<TComponent> data;
    
    public:

        /**
        * @brief Constructor de la clase
        * @param int size 
        */
        Pool(int size = 1000) {data.resize(size);}
        
        /**
        * @brief Destructor virtual de la clase
        */
        virtual ~Pool() = default;

        /**
        * @brief Funcion encargada de notificar si la lista esta vacia
        * @return bool
        */
        bool IsEmpty() const {return data.empty();}

        /**
        * @brief Funcion encargada de retornar el tama;o de la lista
        * @return int
        */
        int GetSize() {return static_cast<int>(data.size());}

        /**
        * @brief Funcion encargada de redimencionar la lista
        * @param int 
        */
        void Resize(int n) {data.resize(n);}

        /**
        * @brief Funcion encargada de limpiar la lista
        */
        void Clear() {data.clear();}

        /**
        * @brief Funcion encargada de agregar un objeto a la lista
        * @param TComponent obj
        */
        void Add(TComponent obj) {data.push_back(obj);}
        
        /**
        * @brief Funcion encargada de colocar un objeto en una posicion espesifica
        * @param unsigned int index
        * @param TComponent obj
        */
        void Set(unsigned int index, TComponent obj) {data[index] = obj;}

        /**
        * @brief Funcion encargada de retornar un objeto especifico
        * @param unsigned int index
        * @return TComponent&
        */
        TComponent& Get(unsigned int index) {
            return static_cast<TComponent&>(data[index]);
        }

        /**
        * @brief Sobrecarga del operador []
        * @param unsigned int index
        * @return TComponent&
        */
        TComponent& operator[](unsigned int index){
            return static_cast<TComponent&>(data[index]);
        }

};
#endif  //  POOL_HPP