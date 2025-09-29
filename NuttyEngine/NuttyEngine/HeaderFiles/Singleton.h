

namespace Nutty 
{
	//generic singleton class for use for subsystems in engine
	template<typename SingletonType> class Singleton
	{
	protected:
		
	public:
		Singleton(){}
		Singleton<SingletonType>(Singleton<SingletonType>& other) = delete; //delete the copy constructor of the singleton 

		void operator=(const Singleton<SingletonType>&) = delete;//singletons shouldnt be assignable

		inline static SingletonType* GetInstance()
		{
			if (instance == nullptr)
			{
				instance = new SingletonType();
			}
			return instance;
		};
	private:
		static SingletonType* instance;

	};
	//static decleration must be done outside of the class
	template<typename SingletonType>
	SingletonType* Singleton<SingletonType>::instance = nullptr;
	//aswell as static functions

	

};