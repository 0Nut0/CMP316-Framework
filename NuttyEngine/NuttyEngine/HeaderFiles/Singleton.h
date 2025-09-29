

namespace Nutty 
{
	//generic singleton class for use for subsystems in engine
	template<typename SingletonType> class Singleton
	{
	protected:
		
	public:
		Singleton() {}
		Singleton<SingletonType>(Singleton<SingletonType>& other) = delete; //delete the copy constructor of the singleton 

		void operator=(const Singleton<SingletonType>&) = delete;//singletons shouldnt be assignable

		inline static Singleton<SingletonType>* GetInstance()
		{
			if (pointer == nullptr)
			{
				pointer = new Singleton<SingletonType>();
				obj = new SingletonType();//provide a single real instance of an object
				return pointer;
			}
			return pointer;
		};
		inline static SingletonType* getRealInstance()
		{
			return obj;
		};

	private:
		static Singleton<SingletonType>* pointer;
		static SingletonType* obj;//the real object instance

	};
	//static decleration must be done outside of the class
	template<typename SingletonType>
	Singleton<SingletonType>* Singleton<SingletonType>::pointer = nullptr;
	//aswell as static functions

	template<typename SingletonType>
	SingletonType* Singleton<SingletonType>::obj = nullptr;
	

};