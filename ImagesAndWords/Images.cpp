#include <iostream>
#include <fstream>
#include <stdint.h>

#include <stdlib.h>		// srand, rand
#include <time.h>

struct ImageHeader
{
	char signature[4];
	uint16_t width;
	uint16_t height;
	unsigned short mode;
};

struct Image
{
	ImageHeader header;
	char* data;
};

bool WriteImage(Image* img, const char* filename)
{
	std::ofstream os(filename, std::ifstream::binary);
	if (!os)
		return false;

	// write header first
	os.write((char*)&img->header, sizeof(ImageHeader));

	// calculate image size
	uint16_t imgsize = img->header.width * img->header.height;

	// write image content
	os.write(img->data, imgsize);

	return true;
}

Image *ReadImage(const char* filename)
{
	std::ifstream is(filename, std::ifstream::binary);
	if (!is)
		return nullptr;

	Image* img = new Image();
	img->data = nullptr;

	// read header first
	is.read((char*)&img->header, sizeof(ImageHeader));
	if (!is) 
	{ 
		delete img; 
		return nullptr; 
	}

	// basic signature check without adding headers
	if (img->header.signature[0] != 'M' ||
		img->header.signature[1] != 'A' ||
		img->header.signature[2] != 'G' ||
		img->header.signature[3] != 'I')
	{
		delete img;
		return nullptr;
	}

	// compute sizes using size_t to avoid 16-bit overflow
	size_t width = img->header.width;
	size_t height = img->header.height;
	if (width == 0 || height == 0)
	{
		delete img;
		return nullptr;
	}

	// overflow detection
	size_t imgsize = width * height;
	if (width != 0 && imgsize / width != height)
	{
		delete img;
		return nullptr;
	}

	// allocate buffer
	img->data = new (std::nothrow) char[imgsize];
	if (!img->data)
	{
		delete img;
		return nullptr;
	}

	// read entire image data in one call (safer than per-row manual copy)
	is.read(img->data, static_cast<std::streamsize>(imgsize));
	if (!is)
	{
		// clean up on failure
		delete[] img->data;
		delete img;
		return nullptr;
	}

	return img;
}

void FreeImage(Image* img)
{
	delete img;
}

Image *GenerateDummyImage(uint16_t width, uint16_t height)
{
	Image* img = new Image();

	// create image header
	memcpy(img->header.signature, "MAGI", 4);
	img->header.width = width;
	img->header.height = height;
	img->header.mode = 1;

	// calculate image size
	uint16_t imgsize = img->header.width * img->header.height;
	img->data = new char[imgsize];

	// generate dummy content
	srand((unsigned int)time(0));
	char* pos = img->data;
	for (int i = 0; i < imgsize; i++)
		*pos++ = rand() % 255;

	return img;
}


int main()
{
	Image *im = ReadImage("img2.magi");
	FreeImage(im);

	return 0;
}
