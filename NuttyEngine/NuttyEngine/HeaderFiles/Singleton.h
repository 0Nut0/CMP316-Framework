

namespace Nutty 
{
	//generic singleton class for use for subsystems in engine
	template<typename SingletonType> class Singleton
	{
	protected:
		
	public:
		Singleton<SingletonType>(Singleton<SingletonType>& other) = delete; //delete the copy constructor of the singleton 

		void operator=(const Singleton<SingletonType>&) = delete;//singletons shouldnt be assignable

		static SingletonType* GetInstance();//function to get a pointer to the singleton class
	private:
		static SingletonType* pointer;

	};
	//static decleration must be done outside of the class
	template<typename SingletonType>
	SingletonType* Singleton<SingletonType>::pointer = nullptr;
	//aswell as static functions
	template<typename SingletonType>
	inline SingletonType* Singleton<SingletonType>::GetInstance()
	{
		if (pointer == nullptr)
		{
			return pointer = new SingletonType();
		}
		else
		{
			return pointer;
		}
	}

	

};