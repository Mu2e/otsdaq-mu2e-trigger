#ifndef _ots_TriggerConfigTable_h_
#define _ots_TriggerConfigTable_h_

#include <condition_variable>
#include <fstream>  // std::fstream
#include <iostream>
#include <mutex>
#include <string>
#include "otsdaq/ConfigurationInterface/ConfigurationManager.h"
#include "otsdaq/TableCore/TableBase.h"

namespace ots
{

// clang-format off
class TriggerConfigTable : public TableBase
{
  public:
	TriggerConfigTable(void);
	virtual ~TriggerConfigTable(void);

	//Methods
	void        init						(ConfigurationManager* configManager)  override;
	void		initPrereqsForARTDAQ		(const ConfigurationManager* configManager) override;
	std::string getStructureAsJSON			(const ConfigurationManager* configManager) override;

private:
	void		generateTriggerEpilogs		(const std::string& triggerTableName,
											 const std::string& triggerTableVersion);
	std::string getPhysicsMenuJsonFileName	(const std::string& triggerTableName,
											 const std::string& triggerTableVersion);
	void		downloadTriggerMenuFromMongoDB	(const std::string& triggerTableName,
											 const std::string& triggerTableVersion,
											 const std::string& outputFileName);

	// Generation runs mongo + python helper processes (seconds, occasionally much
	// longer). The mutex is only held to read/change prereqsState_, never across
	// that work; concurrent callers block on the condition variable instead.
	enum class PrereqsState { NotGenerated, Generating, Generated };
	std::mutex				prereqsGeneratedMutex_;
	std::condition_variable	prereqsGeneratedCondition_;
	PrereqsState			prereqsState_ = PrereqsState::NotGenerated;
};
// clang-format on
}  // namespace ots
#endif
