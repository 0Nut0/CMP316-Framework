namespace Nutty 
{
	struct INuttyEditor 
	{
		virtual void Init() = 0;
		virtual void Shutdown() = 0;
		
		virtual ~INuttyEditor() = default;

	};
}