#ifndef UNIKPOJTER_H
#define UNIKPOJTER_H

template<typename G>
class UnikPojter;

template<typename G, typename ...R>
UnikPojter<G> zbudujUnik(R... r) 
{
    return std::move(UnikPojter<G>(new G(r...)));
}



template <typename T>
class UnikPojter 
{

    template<typename G, typename ...R>
    friend UnikPojter<G> zbudujUnik(R... r); 
    private:
        T* _ptr;
        UnikPojter(T* ptr):
            _ptr(ptr) {}

    public:


        UnikPojter(): _ptr(nullptr) {}

        ~UnikPojter() 
        {
            if (_ptr)
            {
                delete _ptr;
                _ptr = nullptr;
            }
        }

        UnikPojter(const UnikPojter<T> &obj) = delete;
        UnikPojter<T>& operator=(const UnikPojter<T> &obj) = delete;

        UnikPojter(UnikPojter<T> &&obj):
            _ptr(obj._ptr) {
                obj._ptr = nullptr;
            }

        UnikPojter<T>& operator=(UnikPojter<T> &&obj)
        {
            if (_ptr)
                delete _ptr;

            _ptr = obj._ptr;
            obj._ptr = nullptr;

            return *this;
        }

        T operator*()
        {
            return *_ptr;
        }



};

#endif
