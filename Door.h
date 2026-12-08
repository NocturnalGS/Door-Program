#pragma once
#include <string> 
#include <vector>
#include <format>
#include "CsvUtils.h"
#include "HTML.h"

//constants
constexpr size_t MAXTEXTSIZE = 64;
constexpr double SHAKER_PANEL_ALLOWANCE = 0.015625; // reduce panel size for rails and stiles can clamp together
constexpr double RAISED_PANEL_TOLERANCE = 0.03; // How much the door machine takes off of the panel, This needs to be added back to the blank size

//struct forward declarations
struct CsvRow;
struct CsvTable;
struct TigerStopItem;
struct Shaker_CSV_Label;

enum class StockGroup;
enum class FaceType;
enum class Construction;
enum class Orientation;
enum class ShakerPart;

//function forward declarations
inline std::string MakeTigerStopFilename(StockGroup group, double width, std::string jobname);
inline std::string FormatTrimmed(double value);
inline StockGroup GetStockGroup(ShakerPart part);

//struct definitions

enum class StockGroup
{
	Rail,
	Stile,
	Small_Shaker_Rail
};

enum class FaceType
{
	Door,
	Drawer,
	Panel
};

enum class Construction
{
	Slab,
	Shaker,
	ShakerMitered,
	SmallShaker
};

enum class Orientation
{
	VERTICAL,
	HORIZONTAL
};

enum class ShakerPart
{
	TOP_RAIL,
	BOTTOM_RAIL,
	LEFT_STILE,
	RIGHT_STILE,
	MID_RAIL,
	MID_STILE,
	SHAKERPARTCOUNT
};

enum class PanelType
{
	PANEL,
	RAISED_PANEL,
	NONE
};

struct TigerStopItem
{
	StockGroup group;
	std::string material;
	double length;
	unsigned int quantity;
	double nominal_width;
};

struct Shaker_CSV_Label
{
	std::string roomname;
	std::string type;
	std::string cabNumber;
	std::string finishedSize;
	std::string stileLength;
	std::string railLength;
	std::string notes;
};

struct Slab_CSV_Label
{
	std::string roomname;
	std::string type;
	std::string cabNumber;
	std::string finishedSize;
	std::string notes;
};

struct ShakerParts
{
	double width[static_cast<int>(ShakerPart::SHAKERPARTCOUNT)] = {};
	double rabbet = 0.0;
	double stick_tolerance = 0.0;
	double cope_tolerance = 0.0;
	double panel_allowance = 0.0625;
	unsigned int mid_rail_count = 0;
	unsigned int mid_stile_count = 0;
	double GetPartWidth(ShakerPart part, Construction con) const
	{ 
		double adjustment = 0.0;
		if (con == Construction::Shaker || con == Construction::ShakerMitered)
		{
			adjustment = stick_tolerance;
		}

		switch(part)
		{
		case ShakerPart::TOP_RAIL:
		case ShakerPart::BOTTOM_RAIL:
		case ShakerPart::LEFT_STILE:
		case ShakerPart::RIGHT_STILE:
			return width[static_cast<int>(part)] - adjustment;
		case ShakerPart::MID_RAIL:
		case ShakerPart::MID_STILE:
			return width[static_cast<int>(part)] - (adjustment * 2.0);
		default:
			return 0.0;
		}
	}
	std::string GetPartString(ShakerPart part) const
	{
		std::string name = "";
		switch (part)
		{
		case ShakerPart::TOP_RAIL:
			return name += "Top Rail";
		case ShakerPart::BOTTOM_RAIL:
			return name += "Bottom Rail";
		case ShakerPart::LEFT_STILE:
			return name += "Left Stile";
		case ShakerPart::RIGHT_STILE:
			return name += "Right Stile";
		case ShakerPart::MID_RAIL:
			return name += "Mid Rail";
		case ShakerPart::MID_STILE:
			return name += "Mid Stile";
		default:
			return "undefined part";
		}
	}
	double GetCutLength(Construction construction, ShakerPart part, double doorWidth, double doorHeight) const
	{
		if (construction == Construction::Shaker)
		{
			switch (part)
			{
			case ShakerPart::TOP_RAIL:
			case ShakerPart::BOTTOM_RAIL:
				return doorWidth - GetPartWidth(ShakerPart::LEFT_STILE, construction) - GetPartWidth(ShakerPart::RIGHT_STILE, construction) + (rabbet * 2) + cope_tolerance * 2;
			case ShakerPart::MID_RAIL:
				if (mid_rail_count == 0)
					return 0.0;
				return doorWidth - GetPartWidth(ShakerPart::LEFT_STILE, construction) - GetPartWidth(ShakerPart::RIGHT_STILE, construction) + (rabbet * 2) + cope_tolerance * 2;
			case ShakerPart::LEFT_STILE:
			case ShakerPart::RIGHT_STILE:
				return doorHeight;
			case ShakerPart::MID_STILE:
				if (mid_stile_count == 0)
					return 0.0;
				return doorHeight - GetPartWidth(ShakerPart::TOP_RAIL, construction) - GetPartWidth(ShakerPart::BOTTOM_RAIL, construction) - (GetPartWidth(ShakerPart::MID_RAIL, construction) * mid_rail_count) + (rabbet * 2) + cope_tolerance * 2;
			default:
				return 0.0;
			}
		}
		else if (construction == Construction::ShakerMitered)
		{
			switch (part)
			{
			case ShakerPart::TOP_RAIL:
			case ShakerPart::BOTTOM_RAIL:
				return doorWidth;// -GetPartWidth(ShakerPart::LEFT_STILE, construction) - GetPartWidth(ShakerPart::RIGHT_STILE, construction) + (rabbet * 2) + cope_tolerance * 2;
			case ShakerPart::MID_RAIL:
				if (mid_rail_count == 0)
					return 0.0;
				return doorWidth - GetPartWidth(ShakerPart::LEFT_STILE, construction) - GetPartWidth(ShakerPart::RIGHT_STILE, construction) + (rabbet * 2) + cope_tolerance * 2;
			case ShakerPart::LEFT_STILE:
			case ShakerPart::RIGHT_STILE:
				return doorHeight;
			case ShakerPart::MID_STILE:
				if (mid_stile_count == 0)
					return 0.0;
				return doorHeight - GetPartWidth(ShakerPart::TOP_RAIL, construction) - GetPartWidth(ShakerPart::BOTTOM_RAIL, construction) - (GetPartWidth(ShakerPart::MID_RAIL, construction) * mid_rail_count) + (rabbet * 2) + cope_tolerance * 2;
			default:
				return 0.0;
			}
		}
		else if (construction == Construction::SmallShaker)
		{
			switch (part)
			{
			case ShakerPart::TOP_RAIL:
			case ShakerPart::BOTTOM_RAIL:
				return doorWidth - GetPartWidth(ShakerPart::LEFT_STILE, construction) - GetPartWidth(ShakerPart::RIGHT_STILE, construction);
			case ShakerPart::MID_RAIL:
				if (mid_rail_count == 0)
					return 0.0;
				return doorWidth - GetPartWidth(ShakerPart::LEFT_STILE, construction) - GetPartWidth(ShakerPart::RIGHT_STILE, construction);
			case ShakerPart::LEFT_STILE:
			case ShakerPart::RIGHT_STILE:
				return doorHeight;
			case ShakerPart::MID_STILE:
				if (mid_stile_count == 0)
					return 0.0;
				return doorHeight;
			default:
				return 0.0;
			}
		}
		return 0.0;
	}
};

struct Panel
{
	Orientation orientation = Orientation::VERTICAL;
	PanelType panelType = PanelType::NONE;
private:
	double getWidth(Construction cons, ShakerParts parts, double doorWidth) const
	{
		if (cons == Construction::Shaker || cons == Construction::ShakerMitered)
		{
			const double leftStileWidth = parts.GetPartWidth(ShakerPart::LEFT_STILE, cons);
			const double rightStileWidth = parts.GetPartWidth(ShakerPart::RIGHT_STILE, cons);
			const double midStileWidth = parts.GetPartWidth(ShakerPart::MID_STILE, cons) * parts.mid_stile_count;
			double panelWidth = doorWidth - leftStileWidth - rightStileWidth - midStileWidth - SHAKER_PANEL_ALLOWANCE;
			return (panelWidth / (parts.mid_stile_count + 1));
		}
		return doorWidth;
	}
	double getHeight(Construction cons, ShakerParts parts, double doorHeight) const
	{
		if (cons == Construction::Shaker || cons == Construction::ShakerMitered)
		{
			const double topRailWidth = parts.GetPartWidth(ShakerPart::TOP_RAIL, cons);
			const double bottomRailWidth = parts.GetPartWidth(ShakerPart::BOTTOM_RAIL, cons);
			const double midRailWidth = parts.GetPartWidth(ShakerPart::MID_RAIL, cons) * parts.mid_rail_count;
			double panelHeight = doorHeight - topRailWidth - bottomRailWidth - midRailWidth - SHAKER_PANEL_ALLOWANCE;
			return panelHeight / (parts.mid_rail_count + 1);
		}
		return doorHeight;
	}
public:
	double GetPanelWidth(Construction cons, ShakerParts parts, double doorWidth, double doorHeight, bool useOrientation = true) const
	{
		if (useOrientation)
		{
			if (orientation == Orientation::VERTICAL)
				return getWidth(cons, parts, doorWidth);
			else
				return getHeight(cons, parts, doorHeight);
		}
		return getWidth(cons, parts, doorWidth);
	}
	double GetPanelHeight(Construction cons, ShakerParts parts, double doorWidth, double doorHeight, bool useOrientation = true) const
	{
		if (useOrientation)
		{
			if (orientation == Orientation::VERTICAL)
				return getHeight(cons, parts, doorHeight);
			else
				return getWidth(cons, parts, doorWidth);
		}
		return getHeight(cons, parts, doorHeight);
	}
	unsigned int GetPanelCount(Construction cons, ShakerParts parts) const
	{
		bool hasPanel = (panelType != PanelType::NONE);
		if (hasPanel && (cons == Construction::Shaker || cons == Construction::ShakerMitered || cons == Construction::SmallShaker))
			return (parts.mid_rail_count + 1) * (parts.mid_stile_count + 1);

		if (hasPanel)
			return 1;
		return 0;
	}
};

struct Dimensions
{
	double finishedWidth = 0.0;
	double finishedHeight = 0.0;
	double oversizeWidth = 0.0;
	double oversizeHeight = 0.0;
	double bonedetail = 0.0;
	ShakerParts shakerparts;
	Panel panel;
	double GetOversizedWidth() const { return finishedWidth + oversizeWidth - (bonedetail * 2.0); }
	double GetOversizedHeight() const { return finishedHeight + oversizeHeight - (bonedetail * 2.0); }
	double GetFinishedWidth() const { return finishedWidth; }
	double GetFinishedHeight() const { return finishedHeight; }
};

struct Costs
{
	double hardwoodCost;
	double panelCost;
	double assemblyCost;
	double finishingCost;
};

class Door
{
	char roomname[MAXTEXTSIZE] = {};
	char name[MAXTEXTSIZE] = {};
	char label[MAXTEXTSIZE] = {};
	char material[MAXTEXTSIZE] = {};
	char notes[MAXTEXTSIZE] = {};
	Costs costs;
	Dimensions dimensions = {};
	unsigned int quantity = 0;
	Construction construction = {};
	FaceType type = {};

public:
	char* getlabelPtr() { return label; }
	std::string getsvgLabel() const { return label; }
	bool ValidatePanel(double& outWidth, double& outHeight) const;
	bool ValidateShakerParts(std::string& error) const;
	std::string getNotes() const { return "SPECIAL NOTES: " + std::string(notes); }
	bool hasNotes() const { return std::string(notes).length() > 0; }
	unsigned int getQuantity() const { return quantity; }
	double GetShakerPartWidth(ShakerPart part) const { return dimensions.shakerparts.width[static_cast<int>(part)]; }
	double GetBoneDetail() const { return dimensions.bonedetail; }
	double GetRail_Stile_Total_Length() const;
	double GetBoneDetail_Total_Length() const;
	int GetPanelCount() const
	{
		int stiles = dimensions.shakerparts.mid_stile_count + 1;
		int rails = dimensions.shakerparts.mid_rail_count + 1;
		return stiles * rails;
	}
	std::string GetPanelMaterial() const 	
	{
		return std::string(material);
	}
	double GetPanelWidth() const 
	{ 
		return dimensions.panel.GetPanelWidth(construction, dimensions.shakerparts, dimensions.GetOversizedWidth(), dimensions.GetOversizedHeight());
	}
	double GetSmallShakerPanelWidth() const
	{
		return dimensions.panel.GetPanelWidth(construction, dimensions.shakerparts, dimensions.GetOversizedWidth(), dimensions.GetOversizedHeight()) - (dimensions.shakerparts.rabbet * 2);
	}
	double GetPanelHeight() const 
	{ 
		return dimensions.panel.GetPanelHeight(construction, dimensions.shakerparts, dimensions.GetOversizedWidth(), dimensions.GetOversizedHeight());
	}
	double GetSmallShakerPanelHeight() const
	{
		return dimensions.panel.GetPanelHeight(construction, dimensions.shakerparts, dimensions.GetOversizedWidth(), dimensions.GetOversizedHeight()) - (dimensions.shakerparts.rabbet * 2);
	}
	double GetPanelRabbet() const 
	{ 
		double rabbet = dimensions.shakerparts.rabbet - dimensions.shakerparts.panel_allowance;
		if (dimensions.panel.panelType == PanelType::RAISED_PANEL)
			rabbet -= RAISED_PANEL_TOLERANCE;
		return rabbet;
	}
	double GetPanelRabbetSmallShaker() const { return dimensions.shakerparts.rabbet; }
	bool hasMidRail() const { return dimensions.shakerparts.mid_rail_count > 0; }
	bool hasMidStile() const { return dimensions.shakerparts.mid_stile_count > 0; }
	bool hasBoneDetail() const { return dimensions.bonedetail != 0.0; }
	bool hasPanel() const 
	{
		if (construction != Construction::Shaker && construction != Construction::SmallShaker && construction != Construction::ShakerMitered)
			return false;
		return (dimensions.panel.panelType != PanelType::NONE);
	}
	PanelType getPanelType() const
	{
		return dimensions.panel.panelType;
	}
	std::string getMaterialString() const
	{
		return "Material: " + std::string(material);
	}
	std::string getNotesString() const
	{
		return "Notes: " + std::string(notes);
	}
	std::string getLabelString() const
	{
		return "(Label: " + std::string(label) + ")";
	}
	std::string getNameString() const
	{
		return std::string(name);
	}
	std::string getQuantityString() const
	{
		return "Quantity: " + std::to_string(quantity);
	}
	std::string getBoneDetailString(int denom) const
	{
		Fraction bonedetailfrac(dimensions.bonedetail, denom);
		std::string bonedetailstr = "Bone Detail: " + bonedetailfrac.GetDecimalString();
		return bonedetailstr;
	}
	std::string getPanelWidthString(int denom) const
	{
		double rabbet = 0.0;
		if (construction == Construction::Shaker)
			rabbet = GetPanelRabbet() * 2.0;
		double panelWidth = dimensions.panel.GetPanelWidth(construction, dimensions.shakerparts, dimensions.GetOversizedWidth(), dimensions.GetOversizedHeight(), false) + rabbet;
		Fraction panelwidthfrac(panelWidth, denom);
		std::string panelwidthstr = "Panel Width: " + panelwidthfrac.GetDecimalString();
		return panelwidthstr;
	}
	std::string getPanelHeightString(int denom) const
	{
		double rabbet = 0.0;
		if (construction == Construction::Shaker)
			rabbet = GetPanelRabbet() * 2.0;
		double panelHeight = dimensions.panel.GetPanelHeight(construction, dimensions.shakerparts, dimensions.GetOversizedWidth(), dimensions.GetOversizedHeight(), false) + rabbet;
		Fraction panelheightfrac(panelHeight, denom);
		std::string panelheightstr = "Panel Height: " + panelheightfrac.GetDecimalString();
		return panelheightstr;
	}
	std::string getConstructionString() const
	{
		switch (construction)
		{
		case Construction::Slab:
			return "Slab";
		case Construction::Shaker: 
			if(dimensions.panel.panelType == PanelType::RAISED_PANEL)
				return "Raised Panel";
			return "Shaker";
		case Construction::ShakerMitered:
			return "Shaker Mitered";
		case Construction::SmallShaker:
			return "Small Shaker";
		default:
			return "Undefined";
		}
	}
	std::string getTypeString() const
	{
		switch (type)
		{
		case FaceType::Door:
			return "Door";
		case FaceType::Drawer:
			return "Drawer";
		case FaceType::Panel:
			return "Panel";
		default:
			return "Undefined";
		}
	}
	double getFinishedWidth() const { return dimensions.finishedWidth; }
	double getFinishedHeight() const { return dimensions.finishedHeight; }
	double getOversizeWidth() const { return dimensions.oversizeWidth; }
	double getOversizeHeight() const { return dimensions.oversizeHeight; }

	std::string getFinishedSizeLabel(int denom) const
	{
		Fraction finishedwidthfrac(dimensions.finishedWidth, denom);
		Fraction finishedheightfrac(dimensions.finishedHeight, denom);
		std::string finishedsize = finishedwidthfrac.GetFractionStringStrong() + " x " + finishedheightfrac.GetFractionStringStrong();
		return finishedsize;
	}

	std::string getFinishedWidthString(int denom) const
	{
		Fraction finishedwidthfrac(dimensions.finishedWidth, denom);
		std::string finishedwidth = "Finished Width: " + finishedwidthfrac.GetString();
		return finishedwidth;
	}
	std::string getFinishedHeightString(int denom) const
	{
		Fraction finishedheightfrac(dimensions.finishedHeight, denom);
		std::string finishedheight = "Finished Height: " + finishedheightfrac.GetString();
		return finishedheight;
	}
	std::string getOversizeWidthString(int denom) const
	{
		Fraction oversizewidthfrac(dimensions.oversizeWidth, denom);
		std::string sizeStr = "";
		if (dimensions.oversizeWidth > 0.0)
			sizeStr = "Oversize Width: " + oversizewidthfrac.GetDecimalString();
		if (dimensions.oversizeWidth < 0.0)
			sizeStr = "Undersize Width: " + oversizewidthfrac.GetDecimalString();
		return sizeStr;
	}
	std::string getOversizeHeightString(int denom) const
	{
		Fraction oversizeheightfrac(dimensions.oversizeHeight, denom);
		std::string sizeStr = "";
		if (dimensions.oversizeHeight > 0.0)
			sizeStr = "Oversize Height: " + oversizeheightfrac.GetDecimalString();
		if (dimensions.oversizeHeight < 0.0)
			sizeStr = "Undersize Height: " + oversizeheightfrac.GetDecimalString();
		return sizeStr;
	}
	std::string getCutWidthString(int denom) const
	{
		Fraction width(dimensions.GetOversizedWidth(), denom);
		std::string widthstr = "Cut Width: " + width.GetString();
		return widthstr;
	}
	std::string getCutHeightString(int denom) const
	{
		Fraction height(dimensions.GetOversizedHeight(), denom);
		std::string heightstr = "Cut Height: " + height.GetString();
		return heightstr;
	}
	std::string getLeftStileWidthString(int denom) const
	{ 
		Fraction leftstilewidthfrac(dimensions.shakerparts.width[static_cast<int>(ShakerPart::LEFT_STILE)], denom);
		std::string leftstilewidth = "Left Stile " + leftstilewidthfrac.GetDecimalString();
		return leftstilewidth;
	}
	std::string getRightStileWidthString(int denom) const
	{ 
		Fraction rightstilewidthfrac(dimensions.shakerparts.width[static_cast<int>(ShakerPart::RIGHT_STILE)], denom);
		std::string rightstilewidth = "Right Stile " + rightstilewidthfrac.GetDecimalString();
		return rightstilewidth;
	}
	std::string getTopRailWidthString(int denom) const
	{ 
		Fraction toprailwidthfrac(dimensions.shakerparts.width[static_cast<int>(ShakerPart::TOP_RAIL)], denom);
		std::string toprailwidth = "Top Rail " + toprailwidthfrac.GetDecimalString();
		return toprailwidth;
	}
	std::string getBottomRailWidthString(int denom) const
	{ 
		Fraction bottomrailwidthfrac(dimensions.shakerparts.width[static_cast<int>(ShakerPart::BOTTOM_RAIL)], denom);
		std::string bottomrailwidth = "Bottom Rail " + bottomrailwidthfrac.GetDecimalString();
		return bottomrailwidth;
	}
	std::string getMidRailWidthString(int denom) const
	{ 
		if (dimensions.shakerparts.mid_rail_count > 0) 
		{
			Fraction midrailwidthfrac(dimensions.shakerparts.width[static_cast<int>(ShakerPart::MID_RAIL)], denom);
			std::string midrailwidth = "Mid Rail " + midrailwidthfrac.GetDecimalString();
			return midrailwidth;
		} 
		else 
			return "Mid Rail N/A"; 
	}
	std::string getMidStileWidthString(int denom) const
	{ 
		if (dimensions.shakerparts.mid_stile_count > 0) 
		{
			Fraction midstilewidthfrac(dimensions.shakerparts.width[static_cast<int>(ShakerPart::MID_STILE)], denom);
			std::string midstilewidth = "Mid Stile " + midstilewidthfrac.GetDecimalString();
			return midstilewidth;
		} 
		else 
			return "Mid Stile N/A"; 
	}
	std::string getGrainOrientationString() const
	{
		if (dimensions.panel.orientation == Orientation::VERTICAL)
			return "Grain Orientation: Vertical";
		else
			return "Grain Orientation: Horizontal";
	}
	std::string getLeftStileLengthString(int denom) const
	{ 
		Fraction lengthfrac(dimensions.shakerparts.GetCutLength(construction, ShakerPart::LEFT_STILE, dimensions.GetOversizedWidth(), dimensions.GetOversizedHeight()), denom);
		std::string length = "Length: " + lengthfrac.GetDecimalString();
		return length;
	}
	std::string getRightStileLengthString(int denom) const
	{ 
		Fraction lengthfrac(dimensions.shakerparts.GetCutLength(construction, ShakerPart::RIGHT_STILE, dimensions.GetOversizedWidth(), dimensions.GetOversizedHeight()), denom);
		std::string length = "Length: " + lengthfrac.GetDecimalString();
		return length;
	}
	std::string getTopRailLengthString(int denom) const
	{ 
		Fraction lengthfrac(dimensions.shakerparts.GetCutLength(construction, ShakerPart::TOP_RAIL, dimensions.GetOversizedWidth(), dimensions.GetOversizedHeight()), denom);
		std::string length = "Length: " + lengthfrac.GetDecimalString();
		return length;
	}
	std::string getBottomRailLengthString(int denom) const
	{ 
		Fraction lengthfrac(dimensions.shakerparts.GetCutLength(construction, ShakerPart::BOTTOM_RAIL, dimensions.GetOversizedWidth(), dimensions.GetOversizedHeight()), denom);
		std::string length = "Length: " + lengthfrac.GetDecimalString();
		return length;
	}
	std::string getMidRailLengthString(int denom) const
	{ 
		if (dimensions.shakerparts.mid_rail_count > 0) 
		{
			Fraction lengthfrac(dimensions.shakerparts.GetCutLength(construction, ShakerPart::MID_RAIL, dimensions.GetOversizedWidth(), dimensions.GetOversizedHeight()), denom);
			std::string length = "Length: " + lengthfrac.GetDecimalString();
			return length;
		} 
		else 
			return "Length: N/A"; 
	}
	std::string getMidStileLengthString(int denom) const
	{ 
		if (dimensions.shakerparts.mid_stile_count > 0) 
		{
			Fraction lengthfrac(dimensions.shakerparts.GetCutLength(construction, ShakerPart::MID_STILE, dimensions.GetOversizedWidth(), dimensions.GetOversizedHeight()), denom);
			std::string length = "Length: " + lengthfrac.GetDecimalString();
			return length;
		} 
		else 
			return "Length: N/A"; 
	}
	int getMidStilecount() const
	{
		return dimensions.shakerparts.mid_stile_count;
	}
	int getMidRailcount() const
	{
		return dimensions.shakerparts.mid_rail_count;
	}
	int getPanelcount() const
	{
		return dimensions.panel.GetPanelCount(construction, dimensions.shakerparts);
	}
	std::string getPanelName() const
	{
		return name;
	}
	std::string getPanelLabel() const
	{
		return label;
	}
	int getPanelQuantity() const
	{
		return getPanelcount() * quantity;
	}

	Construction getConstruction() const { return construction; }
	bool Create(const CsvRow& row, size_t row_index, std::vector<CsvError>& errors);
	void Print() const;
	void AppendTigerStopCuts(std::vector<TigerStopItem>& cutlist) const;
	void AppendShakerLabel(std::vector<Shaker_CSV_Label>& cutlist) const;
	void AppendSmallShakerLabel(std::vector<Shaker_CSV_Label>& label_list) const;
	void AppendSlabLabel(std::vector<Slab_CSV_Label>& label_list) const;
	double GetPerimeter() const
	{
		return dimensions.finishedWidth * 2.0 + dimensions.finishedHeight * 2;
	}
	double CalculateHardwoodCost() const;
	double CalculatePanelCost() const;
	double CalculateAssemblyCost() const;
	double CalculateFinishingCost() const;
	void PrintCost() const;

private:
	inline bool ReadFaceType(const CsvRow& row, FaceType& out)
	{
		const std::string& s = ToUpper(row["Type"]);

		if (s == "DOOR") { out = FaceType::Door; return true; }
		if (s == "DRAWER") { out = FaceType::Drawer;   return true; }
		if (s == "PANEL") { out = FaceType::Panel; return true; }

		return false;
	}

	inline bool ReadConstruction(const CsvRow& row, Construction& out)
	{
		const std::string& s = ToUpper(row["Construction"]);

		if (s == "SLAB") { out = Construction::Slab; return true; }
		if (s == "SHAKER") { out = Construction::Shaker;   return true; }
		if (s == "SMALL_SHAKER") { out = Construction::SmallShaker; return true; }
		if (s == "SHAKER_MITERED") { out = Construction::ShakerMitered; return true; }

		return false;
	}

	inline bool ReadOrientation(const CsvRow& row, Orientation& out)
	{
		const std::string& s = ToUpper(row["Grain Direction"]);

		if (s == "VERTICAL") { out = Orientation::VERTICAL; return true; }
		if (s == "HORIZONTAL") { out = Orientation::HORIZONTAL;   return true; }

		return false;
	}

	inline bool ReadPanel(const CsvRow& row, PanelType& out)
	{
		const std::string& s = ToUpper(row["Panel"]);

		if (s == "YES") 
		{ 
			out = PanelType::PANEL; 
			return true;
		}
		else if (s == "RAISED")
		{
			out = PanelType::RAISED_PANEL;
			return true;
		}
		else 
			out = PanelType::NONE;

		return false;
	}
};

class DoorList
{
	std::vector<Door> m_doors;
	void ReadCsvTable(CsvTable doorsTable);
	void makeUniqueLabels();
	bool containsShaker() const {
		for (const auto& door : m_doors)
		{
			if (door.getConstruction() == Construction::Shaker || door.getConstruction() == Construction::ShakerMitered)
				return true;
		}
		return false;
	}
	bool containsSmallShaker() const
	{
		for (const auto& door : m_doors)
		{
			if (door.getConstruction() == Construction::SmallShaker)
				return true;
		}
		return false;
	}
	bool containsSlab() const
	{
		for (const auto& door : m_doors)
		{
			if (door.getConstruction() == Construction::Slab)
				return true;
		}
		return false;
	}
public:
	DoorList(CsvTable doorsTable);
	void WriteHTMLReport(const char* folder) const;
	void WriteCostHTMLReport(const char* folder) const;
	void WriteTigerStopCsvs(const std::string& jobname) const;
	void WriteShakerLabelCsv(const std::string& jobname) const;
	void WriteSlabLabelCsv(const std::string& jobname) const;
	void WritePanelCsvs(const std::string& jobname) const;
	void WriteCostCsv(const std::string& jobname) const;
	void Print();
	void OverSize_SanityCheck();
	double CalculateTotalcost() const;
	bool HasShaker()
	{
		if (containsShaker() || containsSmallShaker())
			return true;
		return false;
	}
	double GetTotalPerimeter() const
	
	{
		double perimeter = 0.0;
		for (const auto& door : m_doors)
		{
			perimeter += door.GetPerimeter();
		}
		return perimeter;
	}

	double GetTotalLinearFootage() const

	{
		double length = 0.0;
		for (const auto& door : m_doors)
		{
			length += door.GetRail_Stile_Total_Length();
		}
		double footage = length / 12.0;
		return footage;
	}

	double GetTotalLinearFootageBoneDetail() const

	{
		double length = 0.0;
		for (const auto& door : m_doors)
		{
			length += door.GetBoneDetail_Total_Length();
		}
		double footage = length / 12.0;
		return footage;
	}

};


inline StockGroup GetStockGroup(ShakerPart part)
{
	switch (part)
	{
	case ShakerPart::TOP_RAIL:
	case ShakerPart::BOTTOM_RAIL:
	case ShakerPart::MID_RAIL:
		return StockGroup::Rail;

	case ShakerPart::LEFT_STILE:
	case ShakerPart::RIGHT_STILE:
	case ShakerPart::MID_STILE:
		return StockGroup::Stile;

	default:
		return StockGroup::Rail; // safe fallback
	}
}



inline std::string FormatTrimmed(double value)
{
	// 1. Round to 2 decimal places
	std::string s = std::format("{:.4f}", value);

	// 2. Remove trailing zeros
	if (s.find('.') != std::string::npos)
	{
		s.erase(s.find_last_not_of('0') + 1, std::string::npos);
		// 3. Remove trailing decimal point if it's the last character
		if (s.back() == '.')
		{
			s.pop_back();
		}
	}
	return s;
}

inline std::string MakeTigerStopFilename(StockGroup group, double width, std::string jobname)
{
	std::string g = (group == StockGroup::Rail) ? "Rails" : "Stiles";
	std::string s_width = FormatTrimmed(width);
	std::string formatted_str = std::format("{} {} {}inch", jobname, g, s_width);
	return formatted_str;
}