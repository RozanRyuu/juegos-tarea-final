#ifndef POO_HPP
#define POOL_HPP

#include <vector>

class IPool{
    public:
    virtual ~IPool() = default;
	virtual void Clear() = 0;
};

template <typename TComponent>
class Pool : public IPool {
    private:
    std::vector<TComponent> data;
    
    public:
        Pool(int size = 1000) {data.resize(size);}
        virtual ~Pool() = default;

        bool IsEmpty() const {return data.empty();}

        int GetSize() {return static_cast<int>(data.size());}

        void Resize(int n) {data.resize(n);}

        void Clear() {data.clear();}

        void Add(TComponent obj) {data.push_back(obj);}

        void Set(unsigned int index, TComponent obj) {data[index] = obj;}

        TComponent& Get(unsigned int index) {
            return static_cast<TComponent&>(data[index]);
        }

        TComponent& operator[](unsigned int index){
            return static_cast<TComponent&>(data[index]);
        }

};
#endif  //  POOL_HPP