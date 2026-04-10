#ifndef SZERDPOJTER_H
#define SZERDPOJTER_H

template<typename G>
class SzerdPojter;

template<typename G, typename ...R>
SzerdPojter<G> zbudujSzerd(R... r) 
{
    return std::move(SzerdPojter<G>(new G(r...), new int(1)));
}



template <typename T>
class SzerdPojter 
{

    template<typename G, typename ...R>
    friend SzerdPojter<G> zbudujSzerd(R... r); 
    private:
        T* _ptr;
        int* _count;

        SzerdPojter(T* ptr, int *count):
            _ptr(ptr), _count(count) {}

    public:


        SzerdPojter(): _ptr(nullptr), _count(nullptr) {}

        ~SzerdPojter() 
        {
            if (_count)
            {
                (*_count)--;
                if ((*_count) == 0)
                {
                    delete _count;
                    delete _ptr;

                    _count = nullptr;
                    _ptr = nullptr;
                }
            }
        }

        SzerdPojter(const SzerdPojter<T> &obj):
            _ptr(obj._ptr), _count(obj._count) {
                (*_count)++;
            }
        SzerdPojter<T>& operator=(const SzerdPojter<T> &obj)
        {
            if (this == &obj)
                return *this;

            if (_ptr)
            {
                if (_count)
                {
                    (*_count)--;
                    if ((*_count) == 0)
                    {
                        delete _count;
                        delete _ptr;

                    }
                }               
            }

            _ptr = obj._ptr;
            _count = obj._count;
            (*_count)++;

            return *this;
        }

        SzerdPojter(SzerdPojter<T> &&obj):
            _ptr(obj._ptr), _count(obj._count) {
                obj._ptr = nullptr;
                obj._count = nullptr;
            }

        SzerdPojter<T>& operator=(SzerdPojter<T> &&obj)
        {
            if (this == &obj)
                return *this;

            if (_ptr)
            {
                if (_count)
                {
                    (*_count)--;
                    if ((*_count) == 0)
                    {
                        delete _count;
                        delete _ptr;

                    }
                }               
            }

            _ptr = obj._ptr;
            _count = obj._count;
            obj._count = nullptr;
            obj._ptr = nullptr;

            return *this;
        }

        T operator*()
        {
            return *_ptr;
        }

        int count() const 
        {
            return *(_count);
        }



};

#endif
